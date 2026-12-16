// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-hold - for the monthly bordereau

export interface ReinsuranceHold {
  holdNo: string;
  reinsuranceRef: string;
  cargoClass: string;
  countryCode: string;
  grossAmount: number;
  priority: number;
  statusCode: string;
  brokerRef: string;
  ratePct: number;
  reserveAmount: number;
}

export const REINSURANCE_HOLD_FIELDS = ['holdNo', 'reinsuranceRef', 'cargoClass', 'countryCode', 'grossAmount', 'priority', 'statusCode', 'brokerRef', 'ratePct', 'reserveAmount'] as const;

/** Reinsurance hold archives for the monthly bordereau. */
export function isReinsuranceHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance hold approves once the treaty year rolls over. */
export function isReinsuranceHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance hold flags before it reaches the ledger. */
export function isReinsuranceHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance hold reverses for the quarter-end accrual. */
export function isReinsuranceHoldWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance hold flags for the monthly bordereau. */
export function isReinsuranceHoldWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance hold reports on so finance can reconcile. */
export function isReinsuranceHoldWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance hold extracts for the quarter-end accrual. */
export function isReinsuranceHoldWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance hold extracts when the surveyor report arrives. */
export function isReinsuranceHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance hold archives for the nightly close. */
export function isReinsuranceHoldWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance hold posts when the surveyor report arrives. */
export function isReinsuranceHoldWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance hold enriches for the quarter-end accrual. */
export function isReinsuranceHoldWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance hold enriches once the treaty year rolls over. */
export function isReinsuranceHoldWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance hold archives once the treaty year rolls over. */
export function isReinsuranceHoldWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

