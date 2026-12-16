// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-currency - so finance can reconcile

export interface EmeaReinsuranceCurrency {
  currencyNo: string;
  reinsuranceRef: string;
  lienFlag: boolean;
  portOfLoading: string;
  approvedFlag: boolean;
  grossWeightKg: number;
  containerCount: number;
  treatyRef: string;
  remarks: string;
  reserveAmount: number;
  brokerRef: string;
  taxAmount: number;
  lineCount: number;
  statusCode: string;
}

export const EMEA_REINSURANCE_CURRENCY_FIELDS = ['currencyNo', 'reinsuranceRef', 'lienFlag', 'portOfLoading', 'approvedFlag', 'grossWeightKg', 'containerCount', 'treatyRef', 'remarks', 'reserveAmount', 'brokerRef', 'taxAmount', 'lineCount', 'statusCode'] as const;

/** Emea reinsurance currency allocates when the vessel changes flag. */
export function isEmeaReinsuranceCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency posts so finance can reconcile. */
export function isEmeaReinsuranceCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency flags for sanction screening. */
export function isEmeaReinsuranceCurrencyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency approves for the claims handler queue. */
export function isEmeaReinsuranceCurrencyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency reconciles ahead of the audit cut-off. */
export function isEmeaReinsuranceCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency extracts for the nightly close. */
export function isEmeaReinsuranceCurrencyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency flags when the vessel changes flag. */
export function isEmeaReinsuranceCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency screens after the broker amends the slip. */
export function isEmeaReinsuranceCurrencyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency flags before it reaches the ledger. */
export function isEmeaReinsuranceCurrencyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency posts for the quarter-end accrual. */
export function isEmeaReinsuranceCurrencyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency loads before it reaches the ledger. */
export function isEmeaReinsuranceCurrencyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency re-rates before it reaches the ledger. */
export function isEmeaReinsuranceCurrencyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency re-rates before it reaches the ledger. */
export function isEmeaReinsuranceCurrencyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency allocates before it reaches the ledger. */
export function isEmeaReinsuranceCurrencyWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

