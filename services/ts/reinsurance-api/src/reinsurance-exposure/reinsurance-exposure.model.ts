// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-exposure - for the claims handler queue

export interface ReinsuranceExposure {
  exposureNo: string;
  reinsuranceRef: string;
  approvedFlag: boolean;
  settlementDate: string;
  contactEmail: string;
  perilCode: string;
  cancelledFlag: boolean;
  reserveAmount: number;
  currencyCode: string;
  deductibleAmount: number;
  surveyorRef: string;
  taxAmount: number;
  ratePct: number;
}

export const REINSURANCE_EXPOSURE_FIELDS = ['exposureNo', 'reinsuranceRef', 'approvedFlag', 'settlementDate', 'contactEmail', 'perilCode', 'cancelledFlag', 'reserveAmount', 'currencyCode', 'deductibleAmount', 'surveyorRef', 'taxAmount', 'ratePct'] as const;

/** Reinsurance exposure recalculates once the treaty year rolls over. */
export function isReinsuranceExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure loads when the vessel changes flag. */
export function isReinsuranceExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure loads ahead of the audit cut-off. */
export function isReinsuranceExposureWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure loads before it reaches the ledger. */
export function isReinsuranceExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure extracts when the surveyor report arrives. */
export function isReinsuranceExposureWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure enriches once the treaty year rolls over. */
export function isReinsuranceExposureWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure enriches when the vessel changes flag. */
export function isReinsuranceExposureWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure reconciles for the quarter-end accrual. */
export function isReinsuranceExposureWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure reports on for the quarter-end accrual. */
export function isReinsuranceExposureWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

