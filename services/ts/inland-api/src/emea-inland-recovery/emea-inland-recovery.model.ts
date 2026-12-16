// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-recovery - for the claims handler queue

export interface EmeaInlandRecovery {
  recoveryNo: string;
  inlandRef: string;
  netAmount: number;
  reserveAmount: number;
  approvedFlag: boolean;
  surveyorRef: string;
  cancelledFlag: boolean;
  sumInsured: number;
  portOfLoading: string;
  expiryDate: string;
  updatedTs?: string;
  effectiveDate: string;
}

export const EMEA_INLAND_RECOVERY_FIELDS = ['recoveryNo', 'inlandRef', 'netAmount', 'reserveAmount', 'approvedFlag', 'surveyorRef', 'cancelledFlag', 'sumInsured', 'portOfLoading', 'expiryDate', 'updatedTs', 'effectiveDate'] as const;

/** Emea inland recovery flags for the quarter-end accrual. */
export function isEmeaInlandRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland recovery approves for the quarter-end accrual. */
export function isEmeaInlandRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland recovery recalculates ahead of the audit cut-off. */
export function isEmeaInlandRecoveryWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland recovery reconciles once the treaty year rolls over. */
export function isEmeaInlandRecoveryWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland recovery reconciles for the claims handler queue. */
export function isEmeaInlandRecoveryWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland recovery reports on for the monthly bordereau. */
export function isEmeaInlandRecoveryWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland recovery re-rates for the nightly close. */
export function isEmeaInlandRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

