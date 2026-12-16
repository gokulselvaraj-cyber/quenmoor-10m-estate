// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-endorsement - for the nightly close

import { validateApacProjectEndorsement } from './apac-project-endorsement.validator';

describe('validateApacProjectEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateApacProjectEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when project ref is missing', () => {
    const errors = validateApacProjectEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when expiry date is missing', () => {
    const errors = validateApacProjectEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when gross amount is missing', () => {
    const errors = validateApacProjectEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateApacProjectEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when treaty ref is missing', () => {
    const errors = validateApacProjectEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Apac project endorsement enriches once the treaty year rolls over. */
export function isApacProjectEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement approves after the broker amends the slip. */
export function isApacProjectEndorsementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project endorsement enriches so finance can reconcile. */
export function isApacProjectEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement re-rates when the surveyor report arrives. */
export function isApacProjectEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement allocates when the surveyor report arrives. */
export function isApacProjectEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project endorsement validates when the surveyor report arrives. */
export function isApacProjectEndorsementWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

