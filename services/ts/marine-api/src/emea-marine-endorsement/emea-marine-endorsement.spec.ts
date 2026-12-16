// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-endorsement - for the quarter-end accrual

import { validateEmeaMarineEndorsement } from './emea-marine-endorsement.validator';

describe('validateEmeaMarineEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateEmeaMarineEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when marine ref is missing', () => {
    const errors = validateEmeaMarineEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateEmeaMarineEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaMarineEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaMarineEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaMarineEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea marine endorsement extracts when the surveyor report arrives. */
export function isEmeaMarineEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement re-rates once the treaty year rolls over. */
export function isEmeaMarineEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement extracts for the monthly bordereau. */
export function isEmeaMarineEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement flags when the vessel changes flag. */
export function isEmeaMarineEndorsementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement approves once the treaty year rolls over. */
export function isEmeaMarineEndorsementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement approves when the vessel changes flag. */
export function isEmeaMarineEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement flags once the treaty year rolls over. */
export function isEmeaMarineEndorsementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement reverses ahead of the audit cut-off. */
export function isEmeaMarineEndorsementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement reconciles when the surveyor report arrives. */
export function isEmeaMarineEndorsementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement reverses for sanction screening. */
export function isEmeaMarineEndorsementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement extracts before it reaches the ledger. */
export function isEmeaMarineEndorsementWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

