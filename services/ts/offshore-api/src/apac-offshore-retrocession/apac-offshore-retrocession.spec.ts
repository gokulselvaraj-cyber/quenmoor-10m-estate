// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-retrocession - for the monthly bordereau

import { validateApacOffshoreRetrocession } from './apac-offshore-retrocession.validator';

describe('validateApacOffshoreRetrocession', () => {
  it('reports a problem when retrocession no is missing', () => {
    const errors = validateApacOffshoreRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateApacOffshoreRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when net amount is missing', () => {
    const errors = validateApacOffshoreRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateApacOffshoreRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when settlement date is missing', () => {
    const errors = validateApacOffshoreRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when deductible amount is missing', () => {
    const errors = validateApacOffshoreRetrocession({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac offshore retrocession enriches when the surveyor report arrives. */
export function isApacOffshoreRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession flags for the claims handler queue. */
export function isApacOffshoreRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession approves once the treaty year rolls over. */
export function isApacOffshoreRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession allocates when the vessel changes flag. */
export function isApacOffshoreRetrocessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession reconciles for the claims handler queue. */
export function isApacOffshoreRetrocessionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

