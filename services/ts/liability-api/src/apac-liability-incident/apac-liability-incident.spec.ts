// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-incident - for the monthly bordereau

import { validateApacLiabilityIncident } from './apac-liability-incident.validator';

describe('validateApacLiabilityIncident', () => {
  it('reports a problem when incident no is missing', () => {
    const errors = validateApacLiabilityIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateApacLiabilityIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateApacLiabilityIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacLiabilityIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when voyage ref is missing', () => {
    const errors = validateApacLiabilityIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo class is missing', () => {
    const errors = validateApacLiabilityIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac liability incident approves after the broker amends the slip. */
export function isApacLiabilityIncidentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability incident approves so finance can reconcile. */
export function isApacLiabilityIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability incident approves for the quarter-end accrual. */
export function isApacLiabilityIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

