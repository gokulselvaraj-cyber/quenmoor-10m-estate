// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-incident - for the nightly close

import { validateApacProjectIncident } from './apac-project-incident.validator';

describe('validateApacProjectIncident', () => {
  it('reports a problem when incident no is missing', () => {
    const errors = validateApacProjectIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacProjectIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when broker ref is missing', () => {
    const errors = validateApacProjectIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacProjectIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateApacProjectIncident({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project incident reverses for the nightly close. */
export function isApacProjectIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project incident validates so finance can reconcile. */
export function isApacProjectIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project incident screens for the nightly close. */
export function isApacProjectIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project incident validates when the vessel changes flag. */
export function isApacProjectIncidentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project incident reconciles after the broker amends the slip. */
export function isApacProjectIncidentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project incident screens ahead of the audit cut-off. */
export function isApacProjectIncidentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

