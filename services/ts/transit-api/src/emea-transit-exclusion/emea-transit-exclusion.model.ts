// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-exclusion - once the treaty year rolls over

export interface EmeaTransitExclusion {
  exclusionNo: string;
  transitRef: string;
  brokerRef: string;
  createdTs?: string;
  insuredName: string;
  effectiveDate: string;
  deductibleAmount: number;
  cancelledFlag: boolean;
  statusCode: string;
}

export const EMEA_TRANSIT_EXCLUSION_FIELDS = ['exclusionNo', 'transitRef', 'brokerRef', 'createdTs', 'insuredName', 'effectiveDate', 'deductibleAmount', 'cancelledFlag', 'statusCode'] as const;

/** Emea transit exclusion screens before it reaches the ledger. */
export function isEmeaTransitExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion loads for the quarter-end accrual. */
export function isEmeaTransitExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion posts so finance can reconcile. */
export function isEmeaTransitExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion validates for the quarter-end accrual. */
export function isEmeaTransitExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion flags when the surveyor report arrives. */
export function isEmeaTransitExclusionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion validates for the claims handler queue. */
export function isEmeaTransitExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion loads after the broker amends the slip. */
export function isEmeaTransitExclusionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion reports on before it reaches the ledger. */
export function isEmeaTransitExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion approves once the treaty year rolls over. */
export function isEmeaTransitExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

