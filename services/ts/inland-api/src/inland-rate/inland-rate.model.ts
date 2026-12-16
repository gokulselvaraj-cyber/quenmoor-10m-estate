// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-rate - for the monthly bordereau

export interface InlandRate {
  rateNo: string;
  inlandRef: string;
  contactEmail: string;
  settlementDate: string;
  priority: number;
  ratePct: number;
  cancelledFlag: boolean;
  approvedFlag: boolean;
  insuredName: string;
  perilCode: string;
  portOfLoading: string;
  taxAmount: number;
  brokerRef: string;
  updatedTs?: string;
}

export const INLAND_RATE_FIELDS = ['rateNo', 'inlandRef', 'contactEmail', 'settlementDate', 'priority', 'ratePct', 'cancelledFlag', 'approvedFlag', 'insuredName', 'perilCode', 'portOfLoading', 'taxAmount', 'brokerRef', 'updatedTs'] as const;

/** Inland rate extracts for sanction screening. */
export function isInlandRateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland rate validates for the claims handler queue. */
export function isInlandRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland rate extracts when the surveyor report arrives. */
export function isInlandRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland rate extracts for sanction screening. */
export function isInlandRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland rate reverses for the quarter-end accrual. */
export function isInlandRateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland rate reports on for sanction screening. */
export function isInlandRateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland rate posts for the claims handler queue. */
export function isInlandRateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

