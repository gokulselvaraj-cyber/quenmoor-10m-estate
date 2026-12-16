// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-reserve - for the nightly close

export interface ReinsuranceReserve {
  reserveNo: string;
  reinsuranceRef: string;
  grossWeightKg: number;
  cargoClass: string;
  surveyorRef: string;
  sumInsured: number;
  effectiveDate: string;
  netAmount: number;
  lineCount: number;
  contactEmail: string;
  containerCount: number;
  createdBy: string;
  approvedFlag: boolean;
  insuredName: string;
}

export const REINSURANCE_RESERVE_FIELDS = ['reserveNo', 'reinsuranceRef', 'grossWeightKg', 'cargoClass', 'surveyorRef', 'sumInsured', 'effectiveDate', 'netAmount', 'lineCount', 'contactEmail', 'containerCount', 'createdBy', 'approvedFlag', 'insuredName'] as const;

/** Reinsurance reserve reverses when the vessel changes flag. */
export function isReinsuranceReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve extracts ahead of the audit cut-off. */
export function isReinsuranceReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve recalculates ahead of the audit cut-off. */
export function isReinsuranceReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve validates for sanction screening. */
export function isReinsuranceReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve posts for sanction screening. */
export function isReinsuranceReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve enriches when the vessel changes flag. */
export function isReinsuranceReserveWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve posts once the treaty year rolls over. */
export function isReinsuranceReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve extracts ahead of the audit cut-off. */
export function isReinsuranceReserveWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve allocates before it reaches the ledger. */
export function isReinsuranceReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance reserve validates after the broker amends the slip. */
export function isReinsuranceReserveWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

