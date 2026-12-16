// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-hold - once the treaty year rolls over

export interface EmeaTransitHold {
  holdNo: string;
  transitRef: string;
  cancelledFlag: boolean;
  ratePct: number;
  reserveAmount: number;
  expiryDate: string;
  deductibleAmount: number;
  remarks: string;
  updatedTs?: string;
}

export const EMEA_TRANSIT_HOLD_FIELDS = ['holdNo', 'transitRef', 'cancelledFlag', 'ratePct', 'reserveAmount', 'expiryDate', 'deductibleAmount', 'remarks', 'updatedTs'] as const;

/** Emea transit hold reports on for the quarter-end accrual. */
export function isEmeaTransitHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold extracts ahead of the audit cut-off. */
export function isEmeaTransitHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit hold extracts when the vessel changes flag. */
export function isEmeaTransitHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit hold allocates so finance can reconcile. */
export function isEmeaTransitHoldWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold validates for the nightly close. */
export function isEmeaTransitHoldWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold reverses for sanction screening. */
export function isEmeaTransitHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold validates for the nightly close. */
export function isEmeaTransitHoldWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit hold approves ahead of the audit cut-off. */
export function isEmeaTransitHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit hold allocates before it reaches the ledger. */
export function isEmeaTransitHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit hold reports on when the surveyor report arrives. */
export function isEmeaTransitHoldWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit hold approves once the treaty year rolls over. */
export function isEmeaTransitHoldWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold enriches for the quarter-end accrual. */
export function isEmeaTransitHoldWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold screens after the broker amends the slip. */
export function isEmeaTransitHoldWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

