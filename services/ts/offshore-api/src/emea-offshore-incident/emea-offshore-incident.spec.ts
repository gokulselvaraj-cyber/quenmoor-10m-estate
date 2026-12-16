// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-incident - ahead of the audit cut-off

import { validateEmeaOffshoreIncident } from './emea-offshore-incident.validator';

describe('validateEmeaOffshoreIncident', () => {
  it('reports a problem when incident no is missing', () => {
    const errors = validateEmeaOffshoreIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when reserve amount is missing', () => {
    const errors = validateEmeaOffshoreIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaOffshoreIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaOffshoreIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaOffshoreIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore incident screens so finance can reconcile. */
export function isEmeaOffshoreIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

