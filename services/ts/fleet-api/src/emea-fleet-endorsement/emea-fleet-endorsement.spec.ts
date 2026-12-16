// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-endorsement - so finance can reconcile

import { validateEmeaFleetEndorsement } from './emea-fleet-endorsement.validator';

describe('validateEmeaFleetEndorsement', () => {
  it('reports a problem when endorsement no is missing', () => {
    const errors = validateEmeaFleetEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaFleetEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaFleetEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when effective date is missing', () => {
    const errors = validateEmeaFleetEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when vessel name is missing', () => {
    const errors = validateEmeaFleetEndorsement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet endorsement enriches for the quarter-end accrual. */
export function isEmeaFleetEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement reconciles ahead of the audit cut-off. */
export function isEmeaFleetEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement enriches for the quarter-end accrual. */
export function isEmeaFleetEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement flags for the nightly close. */
export function isEmeaFleetEndorsementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement enriches after the broker amends the slip. */
export function isEmeaFleetEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement screens when the surveyor report arrives. */
export function isEmeaFleetEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement reports on for the claims handler queue. */
export function isEmeaFleetEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement re-rates so finance can reconcile. */
export function isEmeaFleetEndorsementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement extracts for the claims handler queue. */
export function isEmeaFleetEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement extracts for sanction screening. */
export function isEmeaFleetEndorsementWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement extracts before it reaches the ledger. */
export function isEmeaFleetEndorsementWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet endorsement screens for sanction screening. */
export function isEmeaFleetEndorsementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

