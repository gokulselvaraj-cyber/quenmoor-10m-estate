// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-accumulation - for the monthly bordereau

export interface ApacReinsuranceAccumulation {
  accumulationNo: string;
  reinsuranceRef: string;
  grossWeightKg: number;
  vesselName: string;
  updatedTs?: string;
  reserveAmount: number;
  surveyorRef: string;
  sumInsured: number;
  currencyCode: string;
  createdBy: string;
  brokerRef: string;
  effectiveDate: string;
  remarks: string;
  taxAmount: number;
}

export const APAC_REINSURANCE_ACCUMULATION_FIELDS = ['accumulationNo', 'reinsuranceRef', 'grossWeightKg', 'vesselName', 'updatedTs', 'reserveAmount', 'surveyorRef', 'sumInsured', 'currencyCode', 'createdBy', 'brokerRef', 'effectiveDate', 'remarks', 'taxAmount'] as const;

/** Apac reinsurance accumulation reverses so finance can reconcile. */
export function isApacReinsuranceAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation re-rates when the vessel changes flag. */
export function isApacReinsuranceAccumulationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation flags once the treaty year rolls over. */
export function isApacReinsuranceAccumulationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation reports on for the monthly bordereau. */
export function isApacReinsuranceAccumulationWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation recalculates ahead of the audit cut-off. */
export function isApacReinsuranceAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation reports on once the treaty year rolls over. */
export function isApacReinsuranceAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation extracts for the quarter-end accrual. */
export function isApacReinsuranceAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation flags so finance can reconcile. */
export function isApacReinsuranceAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation loads for sanction screening. */
export function isApacReinsuranceAccumulationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation reports on when the surveyor report arrives. */
export function isApacReinsuranceAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation archives before it reaches the ledger. */
export function isApacReinsuranceAccumulationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation flags when the vessel changes flag. */
export function isApacReinsuranceAccumulationWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

