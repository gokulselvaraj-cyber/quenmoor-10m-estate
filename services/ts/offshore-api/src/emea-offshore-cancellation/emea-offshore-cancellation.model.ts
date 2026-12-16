// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-cancellation - ahead of the audit cut-off

export interface EmeaOffshoreCancellation {
  cancellationNo: string;
  offshoreRef: string;
  grossAmount: number;
  lineCount: number;
  priority: number;
  sumInsured: number;
  currencyCode: string;
  voyageRef: string;
  lienFlag: boolean;
}

export const EMEA_OFFSHORE_CANCELLATION_FIELDS = ['cancellationNo', 'offshoreRef', 'grossAmount', 'lineCount', 'priority', 'sumInsured', 'currencyCode', 'voyageRef', 'lienFlag'] as const;

/** Emea offshore cancellation reports on before it reaches the ledger. */
export function isEmeaOffshoreCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation allocates so finance can reconcile. */
export function isEmeaOffshoreCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation screens for the claims handler queue. */
export function isEmeaOffshoreCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation screens for the quarter-end accrual. */
export function isEmeaOffshoreCancellationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation extracts ahead of the audit cut-off. */
export function isEmeaOffshoreCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation reconciles so finance can reconcile. */
export function isEmeaOffshoreCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation loads for the monthly bordereau. */
export function isEmeaOffshoreCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation enriches for sanction screening. */
export function isEmeaOffshoreCancellationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation archives for the quarter-end accrual. */
export function isEmeaOffshoreCancellationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation enriches for the monthly bordereau. */
export function isEmeaOffshoreCancellationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cancellation approves so finance can reconcile. */
export function isEmeaOffshoreCancellationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

