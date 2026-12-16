// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-hold - when the surveyor report arrives

export interface EmeaReinsuranceHold {
  holdNo: string;
  reinsuranceRef: string;
  lienFlag: boolean;
  settlementDate: string;
  treatyRef: string;
  cancelledFlag: boolean;
  lineCount: number;
  netAmount: number;
  deductibleAmount: number;
  perilCode: string;
}

export const EMEA_REINSURANCE_HOLD_FIELDS = ['holdNo', 'reinsuranceRef', 'lienFlag', 'settlementDate', 'treatyRef', 'cancelledFlag', 'lineCount', 'netAmount', 'deductibleAmount', 'perilCode'] as const;

/** Emea reinsurance hold enriches so finance can reconcile. */
export function isEmeaReinsuranceHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold screens once the treaty year rolls over. */
export function isEmeaReinsuranceHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold archives for sanction screening. */
export function isEmeaReinsuranceHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold re-rates once the treaty year rolls over. */
export function isEmeaReinsuranceHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold reports on before it reaches the ledger. */
export function isEmeaReinsuranceHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold archives when the surveyor report arrives. */
export function isEmeaReinsuranceHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold archives after the broker amends the slip. */
export function isEmeaReinsuranceHoldWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold flags for the monthly bordereau. */
export function isEmeaReinsuranceHoldWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold reconciles for sanction screening. */
export function isEmeaReinsuranceHoldWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold extracts for the claims handler queue. */
export function isEmeaReinsuranceHoldWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold loads after the broker amends the slip. */
export function isEmeaReinsuranceHoldWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold archives for sanction screening. */
export function isEmeaReinsuranceHoldWithinLimit7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold allocates when the surveyor report arrives. */
export function isEmeaReinsuranceHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold allocates so finance can reconcile. */
export function isEmeaReinsuranceHoldWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold reverses before it reaches the ledger. */
export function isEmeaReinsuranceHoldWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

