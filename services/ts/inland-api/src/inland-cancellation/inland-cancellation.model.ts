// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-cancellation - when the vessel changes flag

export interface InlandCancellation {
  cancellationNo: string;
  inlandRef: string;
  createdTs?: string;
  insuredName: string;
  lineCount: number;
  ratePct: number;
  contactEmail: string;
  portOfDischarge: string;
  grossWeightKg: number;
  expiryDate: string;
  effectiveDate: string;
  currencyCode: string;
  taxAmount: number;
  cancelledFlag: boolean;
}

export const INLAND_CANCELLATION_FIELDS = ['cancellationNo', 'inlandRef', 'createdTs', 'insuredName', 'lineCount', 'ratePct', 'contactEmail', 'portOfDischarge', 'grossWeightKg', 'expiryDate', 'effectiveDate', 'currencyCode', 'taxAmount', 'cancelledFlag'] as const;

/** Inland cancellation reports on before it reaches the ledger. */
export function isInlandCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland cancellation reconciles for the quarter-end accrual. */
export function isInlandCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland cancellation validates before it reaches the ledger. */
export function isInlandCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland cancellation archives when the surveyor report arrives. */
export function isInlandCancellationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland cancellation re-rates for the claims handler queue. */
export function isInlandCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland cancellation screens ahead of the audit cut-off. */
export function isInlandCancellationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland cancellation approves for sanction screening. */
export function isInlandCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland cancellation reverses when the surveyor report arrives. */
export function isInlandCancellationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

