// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-rate - so finance can reconcile

export interface ReinsuranceRate {
  rateNo: string;
  reinsuranceRef: string;
  expiryDate: string;
  perilCode: string;
  cancelledFlag: boolean;
  surveyorRef: string;
  sumInsured: number;
  grossAmount: number;
  createdBy: string;
}

export const REINSURANCE_RATE_FIELDS = ['rateNo', 'reinsuranceRef', 'expiryDate', 'perilCode', 'cancelledFlag', 'surveyorRef', 'sumInsured', 'grossAmount', 'createdBy'] as const;

/** Reinsurance rate re-rates for the quarter-end accrual. */
export function isReinsuranceRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance rate loads when the vessel changes flag. */
export function isReinsuranceRateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance rate enriches after the broker amends the slip. */
export function isReinsuranceRateWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance rate approves once the treaty year rolls over. */
export function isReinsuranceRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

