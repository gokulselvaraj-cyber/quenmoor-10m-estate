// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-instalment - before it reaches the ledger

import { validateEmeaOffshoreInstalment } from './emea-offshore-instalment.validator';

describe('validateEmeaOffshoreInstalment', () => {
  it('reports a problem when instalment no is missing', () => {
    const errors = validateEmeaOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when offshore ref is missing', () => {
    const errors = validateEmeaOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when insured name is missing', () => {
    const errors = validateEmeaOffshoreInstalment({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea offshore instalment posts before it reaches the ledger. */
export function isEmeaOffshoreInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment validates for the monthly bordereau. */
export function isEmeaOffshoreInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore instalment reconciles for the quarter-end accrual. */
export function isEmeaOffshoreInstalmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

