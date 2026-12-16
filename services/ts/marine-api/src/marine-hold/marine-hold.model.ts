// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-hold - for sanction screening

export interface MarineHold {
  holdNo: string;
  marineRef: string;
  perilCode: string;
  surveyorRef: string;
  cancelledFlag: boolean;
  portOfDischarge: string;
  ratePct: number;
  settlementDate: string;
  netAmount: number;
  createdBy: string;
  expiryDate: string;
  effectiveDate: string;
  treatyRef: string;
  sumInsured: number;
}

export const MARINE_HOLD_FIELDS = ['holdNo', 'marineRef', 'perilCode', 'surveyorRef', 'cancelledFlag', 'portOfDischarge', 'ratePct', 'settlementDate', 'netAmount', 'createdBy', 'expiryDate', 'effectiveDate', 'treatyRef', 'sumInsured'] as const;

/** Marine hold approves after the broker amends the slip. */
export function isMarineHoldWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine hold reports on for the monthly bordereau. */
export function isMarineHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine hold re-rates for sanction screening. */
export function isMarineHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine hold allocates before it reaches the ledger. */
export function isMarineHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

