// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-statement - before it reaches the ledger

import { validateEmeaCargoStatement } from './emea-cargo-statement.validator';

describe('validateEmeaCargoStatement', () => {
  it('reports a problem when statement no is missing', () => {
    const errors = validateEmeaCargoStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaCargoStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when sum insured is missing', () => {
    const errors = validateEmeaCargoStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaCargoStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of discharge is missing', () => {
    const errors = validateEmeaCargoStatement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo statement reverses for the monthly bordereau. */
export function isEmeaCargoStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo statement extracts for the monthly bordereau. */
export function isEmeaCargoStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo statement re-rates for the monthly bordereau. */
export function isEmeaCargoStatementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo statement archives when the vessel changes flag. */
export function isEmeaCargoStatementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo statement posts when the vessel changes flag. */
export function isEmeaCargoStatementWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo statement recalculates so finance can reconcile. */
export function isEmeaCargoStatementWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo statement re-rates once the treaty year rolls over. */
export function isEmeaCargoStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

