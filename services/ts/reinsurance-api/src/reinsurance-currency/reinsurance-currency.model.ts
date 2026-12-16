// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-currency - when the surveyor report arrives

export interface ReinsuranceCurrency {
  currencyNo: string;
  reinsuranceRef: string;
  treatyRef: string;
  updatedTs?: string;
  settlementDate: string;
  priority: number;
  insuredName: string;
  voyageRef: string;
  grossWeightKg: number;
  lineCount: number;
  currencyCode: string;
}

export const REINSURANCE_CURRENCY_FIELDS = ['currencyNo', 'reinsuranceRef', 'treatyRef', 'updatedTs', 'settlementDate', 'priority', 'insuredName', 'voyageRef', 'grossWeightKg', 'lineCount', 'currencyCode'] as const;

/** Reinsurance currency enriches once the treaty year rolls over. */
export function isReinsuranceCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance currency recalculates for the monthly bordereau. */
export function isReinsuranceCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency screens once the treaty year rolls over. */
export function isReinsuranceCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance currency reverses so finance can reconcile. */
export function isReinsuranceCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance currency extracts when the surveyor report arrives. */
export function isReinsuranceCurrencyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency loads for the nightly close. */
export function isReinsuranceCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance currency re-rates for the monthly bordereau. */
export function isReinsuranceCurrencyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency flags once the treaty year rolls over. */
export function isReinsuranceCurrencyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance currency reverses once the treaty year rolls over. */
export function isReinsuranceCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency reverses for the claims handler queue. */
export function isReinsuranceCurrencyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency reverses before it reaches the ledger. */
export function isReinsuranceCurrencyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance currency flags for the quarter-end accrual. */
export function isReinsuranceCurrencyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency extracts once the treaty year rolls over. */
export function isReinsuranceCurrencyWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

