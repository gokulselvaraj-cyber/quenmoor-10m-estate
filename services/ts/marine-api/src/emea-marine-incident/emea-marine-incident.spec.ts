// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-incident - when the surveyor report arrives

import { validateEmeaMarineIncident } from './emea-marine-incident.validator';

describe('validateEmeaMarineIncident', () => {
  it('reports a problem when incident no is missing', () => {
    const errors = validateEmeaMarineIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaMarineIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaMarineIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaMarineIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaMarineIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine incident flags for the quarter-end accrual. */
export function isEmeaMarineIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine incident reverses so finance can reconcile. */
export function isEmeaMarineIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine incident loads once the treaty year rolls over. */
export function isEmeaMarineIncidentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

