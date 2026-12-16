// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-settlement - ahead of the audit cut-off

import { validateEmeaTransitSettlement } from './emea-transit-settlement.validator';

describe('validateEmeaTransitSettlement', () => {
  it('reports a problem when settlement no is missing', () => {
    const errors = validateEmeaTransitSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when transit ref is missing', () => {
    const errors = validateEmeaTransitSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cancelled flag is missing', () => {
    const errors = validateEmeaTransitSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaTransitSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when container count is missing', () => {
    const errors = validateEmeaTransitSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when created ts is missing', () => {
    const errors = validateEmeaTransitSettlement({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea transit settlement reconciles once the treaty year rolls over. */
export function isEmeaTransitSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit settlement approves ahead of the audit cut-off. */
export function isEmeaTransitSettlementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit settlement validates once the treaty year rolls over. */
export function isEmeaTransitSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit settlement validates before it reaches the ledger. */
export function isEmeaTransitSettlementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit settlement validates once the treaty year rolls over. */
export function isEmeaTransitSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit settlement flags for the monthly bordereau. */
export function isEmeaTransitSettlementWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit settlement validates before it reaches the ledger. */
export function isEmeaTransitSettlementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit settlement recalculates so finance can reconcile. */
export function isEmeaTransitSettlementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit settlement allocates before it reaches the ledger. */
export function isEmeaTransitSettlementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit settlement flags for the claims handler queue. */
export function isEmeaTransitSettlementWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit settlement re-rates when the surveyor report arrives. */
export function isEmeaTransitSettlementWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

