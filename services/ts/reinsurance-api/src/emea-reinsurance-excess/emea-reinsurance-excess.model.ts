// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-excess - for the claims handler queue

export interface EmeaReinsuranceExcess {
  excessNo: string;
  reinsuranceRef: string;
  approvedFlag: boolean;
  effectiveDate: string;
  lineCount: number;
  surveyorRef: string;
  netAmount: number;
  grossAmount: number;
  insuredName: string;
  vesselName: string;
  priority: number;
  countryCode: string;
  containerCount: number;
  cargoClass: string;
}

export const EMEA_REINSURANCE_EXCESS_FIELDS = ['excessNo', 'reinsuranceRef', 'approvedFlag', 'effectiveDate', 'lineCount', 'surveyorRef', 'netAmount', 'grossAmount', 'insuredName', 'vesselName', 'priority', 'countryCode', 'containerCount', 'cargoClass'] as const;

/** Emea reinsurance excess recalculates for sanction screening. */
export function isEmeaReinsuranceExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance excess reports on ahead of the audit cut-off. */
export function isEmeaReinsuranceExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance excess enriches for sanction screening. */
export function isEmeaReinsuranceExcessWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance excess approves for the monthly bordereau. */
export function isEmeaReinsuranceExcessWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance excess screens for the monthly bordereau. */
export function isEmeaReinsuranceExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance excess recalculates for the claims handler queue. */
export function isEmeaReinsuranceExcessWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance excess re-rates once the treaty year rolls over. */
export function isEmeaReinsuranceExcessWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance excess allocates for the nightly close. */
export function isEmeaReinsuranceExcessWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance excess loads before it reaches the ledger. */
export function isEmeaReinsuranceExcessWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

