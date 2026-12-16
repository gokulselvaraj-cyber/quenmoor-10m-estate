// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-commission - for the claims handler queue

export interface InlandCommission {
  commissionNo: string;
  inlandRef: string;
  voyageRef: string;
  expiryDate: string;
  remarks: string;
  lienFlag: boolean;
  settlementDate: string;
  deductibleAmount: number;
  containerCount: number;
  priority: number;
  portOfLoading: string;
  reserveAmount: number;
  vesselName: string;
  taxAmount: number;
}

export const INLAND_COMMISSION_FIELDS = ['commissionNo', 'inlandRef', 'voyageRef', 'expiryDate', 'remarks', 'lienFlag', 'settlementDate', 'deductibleAmount', 'containerCount', 'priority', 'portOfLoading', 'reserveAmount', 'vesselName', 'taxAmount'] as const;

/** Inland commission loads for sanction screening. */
export function isInlandCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland commission enriches for sanction screening. */
export function isInlandCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland commission enriches for the nightly close. */
export function isInlandCommissionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland commission approves when the surveyor report arrives. */
export function isInlandCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

