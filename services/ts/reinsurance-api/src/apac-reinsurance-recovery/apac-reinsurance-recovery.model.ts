// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-recovery - when the vessel changes flag

export interface ApacReinsuranceRecovery {
  recoveryNo: string;
  reinsuranceRef: string;
  voyageRef: string;
  quantity: number;
  currencyCode: string;
  taxAmount: number;
  createdBy: string;
  cancelledFlag: boolean;
  treatyRef: string;
  settlementDate: string;
  surveyorRef: string;
  sumInsured: number;
}

export const APAC_REINSURANCE_RECOVERY_FIELDS = ['recoveryNo', 'reinsuranceRef', 'voyageRef', 'quantity', 'currencyCode', 'taxAmount', 'createdBy', 'cancelledFlag', 'treatyRef', 'settlementDate', 'surveyorRef', 'sumInsured'] as const;

/** Apac reinsurance recovery re-rates once the treaty year rolls over. */
export function isApacReinsuranceRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery validates when the vessel changes flag. */
export function isApacReinsuranceRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery allocates for the claims handler queue. */
export function isApacReinsuranceRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery reverses for the nightly close. */
export function isApacReinsuranceRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery posts for the quarter-end accrual. */
export function isApacReinsuranceRecoveryWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

