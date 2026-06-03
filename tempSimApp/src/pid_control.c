#include <stdlib.h>
#include <time.h>

#include <dbDefs.h>
#include <subRecord.h>
#include <registryFunction.h>
#include <epicsExport.h>

typedef struct {
    double temp;
    double rate;
    int dir;
} SimState;

typedef struct {
    double last_err;
    double integral;
    int initialized;
} PidState;

static double frand_range(double lo, double hi)
{
    return lo + ((double)rand() / (double)RAND_MAX) * (hi - lo);
}

static void ensure_rng_seeded(void)
{
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned)time(NULL));
        seeded = 1;
    }
}

static SimState *get_sim_state(struct subRecord *psub)
{
    SimState *state = (SimState *)psub->dpvt;
    if (!state) {
        state = (SimState *)calloc(1, sizeof(*state));
        if (!state) {
            return NULL;
        }
        ensure_rng_seeded();
        state->rate = frand_range(0.1, 10.0);
        state->temp = psub->val;
        state->dir  = +1;
        psub->dpvt = state;
    }
    return state;
}

static PidState *get_pid_state(struct subRecord *psub)
{
    PidState *state = (PidState *)psub->dpvt;
    if (!state) {
        state = (PidState *)calloc(1, sizeof(*state));
        if (!state) {
            return NULL;
        }
        psub->dpvt = state;
    }
    return state;
}

long simulate(struct subRecord *psub)
{
    const double dt = 1.0;

    SimState *state = get_sim_state(psub);
    if (!state) {
        return 1;
    }

    double corr = psub->a;
    state->temp += (state->dir * state->rate + corr) * dt;

    if (state->temp >= 200.0) {
        state->temp = 200.0;
        state->dir  = -1;
        ensure_rng_seeded();
        state->rate = frand_range(0.1, 10.0);
    }
    if (state->temp <= 0.0) {
        state->temp = 0.0;
        state->dir  = +1;
        ensure_rng_seeded();
        state->rate = frand_range(0.1, 10.0);
    }

    psub->val = state->temp;
    psub->udf = FALSE;
    return 0;
}

long pidControl(struct subRecord *psub)
{
    const double DT   = 1.0;
    const double IMAX = 100.0;
    const double OMAX = 50.0;

    PidState *state = get_pid_state(psub);
    if (!state) {
        return 1;
    }

    double sp = psub->a;
    double fb = psub->b;
    double kp = psub->c;
    double ki = psub->d;
    double kd = psub->e;
    int    en = (psub->f != 0.0);

    if (!en) {
        state->last_err = 0.0;
        state->integral = 0.0;
        state->initialized = 0;
        psub->val = 0.0;
        psub->udf = FALSE;
        return 0;
    }

    double err = sp - fb;
    if (!state->initialized) {
        state->last_err = err;
        state->initialized = 1;
    }

    state->integral += err * DT;
    if (state->integral >  IMAX) state->integral =  IMAX;
    if (state->integral < -IMAX) state->integral = -IMAX;

    double deriv = (err - state->last_err) / DT;
    double out   = kp * err + ki * state->integral + kd * deriv;
    state->last_err = err;

    if (out >  OMAX) out =  OMAX;
    if (out < -OMAX) out = -OMAX;

    psub->val = out;
    psub->udf = FALSE;
    return 0;
}

static registryFunctionRef tempControlRef[] = {
    {"simulate",   (REGISTRYFUNCTION)simulate},
    {"pidControl", (REGISTRYFUNCTION)pidControl}
};

static void tempControlRegister(void)
{
    registryFunctionRefAdd(tempControlRef, NELEMENTS(tempControlRef));
}

epicsExportRegistrar(tempControlRegister);
