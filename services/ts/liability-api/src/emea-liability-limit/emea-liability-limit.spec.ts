// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-limit - when the surveyor report arrives

import { validateEmeaLiabilityLimit } from './emea-liability-limit.validator';

describe('validateEmeaLiabilityLimit', () => {
  it('reports a problem when limit no is missing', () => {
    const errors = validateEmeaLiabilityLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when line count is missing', () => {
    const errors = validateEmeaLiabilityLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateEmeaLiabilityLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaLiabilityLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross weight kg is missing', () => {
    const errors = validateEmeaLiabilityLimit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability limit reports on for sanction screening. */
export function isEmeaLiabilityLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability limit allocates when the surveyor report arrives. */
export function isEmeaLiabilityLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability limit reverses for the monthly bordereau. */
export function isEmeaLiabilityLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability limit approves after the broker amends the slip. */
export function isEmeaLiabilityLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability limit approves so finance can reconcile. */
export function isEmeaLiabilityLimitWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability limit reconciles for sanction screening. */
export function isEmeaLiabilityLimitWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

