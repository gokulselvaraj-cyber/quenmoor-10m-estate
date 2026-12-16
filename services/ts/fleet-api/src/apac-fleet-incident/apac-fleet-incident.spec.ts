// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-incident - when the surveyor report arrives

import { validateApacFleetIncident } from './apac-fleet-incident.validator';

describe('validateApacFleetIncident', () => {
  it('reports a problem when incident no is missing', () => {
    const errors = validateApacFleetIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateApacFleetIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateApacFleetIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateApacFleetIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateApacFleetIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateApacFleetIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac fleet incident reports on before it reaches the ledger. */
export function isApacFleetIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet incident flags ahead of the audit cut-off. */
export function isApacFleetIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

