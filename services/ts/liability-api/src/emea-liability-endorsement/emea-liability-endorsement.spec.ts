// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-endorsement - for the monthly bordereau

import { validateEmeaLiabilityEndorsement } from './emea-liability-endorsement.validator';

describe('validateEmeaLiabilityEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateEmeaLiabilityEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when liability ref is missing', () => {
    const errors = validateEmeaLiabilityEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaLiabilityEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when quantity is missing', () => {
    const errors = validateEmeaLiabilityEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when country code is missing', () => {
    const errors = validateEmeaLiabilityEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when currency code is missing', () => {
    const errors = validateEmeaLiabilityEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea liability endorsement approves when the vessel changes flag. */
export function isEmeaLiabilityEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability endorsement reports on for the monthly bordereau. */
export function isEmeaLiabilityEndorsementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability endorsement reconciles ahead of the audit cut-off. */
export function isEmeaLiabilityEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability endorsement validates for the nightly close. */
export function isEmeaLiabilityEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability endorsement recalculates when the vessel changes flag. */
export function isEmeaLiabilityEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability endorsement enriches for the nightly close. */
export function isEmeaLiabilityEndorsementWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

