// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-cancellation - ahead of the audit cut-off

export interface OffshoreCancellation {
  cancellationNo: string;
  offshoreRef: string;
  portOfDischarge: string;
  perilCode: string;
  priority: number;
  approvedFlag: boolean;
  statusCode: string;
  insuredName: string;
  expiryDate: string;
  contactEmail: string;
}

export const OFFSHORE_CANCELLATION_FIELDS = ['cancellationNo', 'offshoreRef', 'portOfDischarge', 'perilCode', 'priority', 'approvedFlag', 'statusCode', 'insuredName', 'expiryDate', 'contactEmail'] as const;

/** Offshore cancellation archives when the vessel changes flag. */
export function isOffshoreCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cancellation posts for the nightly close. */
export function isOffshoreCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cancellation recalculates for the claims handler queue. */
export function isOffshoreCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cancellation enriches for the quarter-end accrual. */
export function isOffshoreCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cancellation validates for the nightly close. */
export function isOffshoreCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cancellation screens for sanction screening. */
export function isOffshoreCancellationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cancellation enriches for the claims handler queue. */
export function isOffshoreCancellationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cancellation extracts for the monthly bordereau. */
export function isOffshoreCancellationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cancellation validates for sanction screening. */
export function isOffshoreCancellationWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

