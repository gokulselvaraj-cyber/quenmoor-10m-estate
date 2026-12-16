// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-insured - for the nightly close

export interface ReinsuranceInsured {
  insuredNo: string;
  reinsuranceRef: string;
  netAmount: number;
  surveyorRef: string;
  settlementDate: string;
  contactEmail: string;
  updatedTs?: string;
  approvedFlag: boolean;
  ratePct: number;
  remarks: string;
  vesselName: string;
}

export const REINSURANCE_INSURED_FIELDS = ['insuredNo', 'reinsuranceRef', 'netAmount', 'surveyorRef', 'settlementDate', 'contactEmail', 'updatedTs', 'approvedFlag', 'ratePct', 'remarks', 'vesselName'] as const;

/** Reinsurance insured posts once the treaty year rolls over. */
export function isReinsuranceInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance insured archives before it reaches the ledger. */
export function isReinsuranceInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance insured reconciles when the vessel changes flag. */
export function isReinsuranceInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance insured reports on when the vessel changes flag. */
export function isReinsuranceInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance insured enriches when the vessel changes flag. */
export function isReinsuranceInsuredWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance insured reports on once the treaty year rolls over. */
export function isReinsuranceInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance insured reverses so finance can reconcile. */
export function isReinsuranceInsuredWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance insured reverses before it reaches the ledger. */
export function isReinsuranceInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance insured posts for sanction screening. */
export function isReinsuranceInsuredWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance insured recalculates ahead of the audit cut-off. */
export function isReinsuranceInsuredWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance insured re-rates for the claims handler queue. */
export function isReinsuranceInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance insured extracts when the vessel changes flag. */
export function isReinsuranceInsuredWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance insured validates after the broker amends the slip. */
export function isReinsuranceInsuredWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

