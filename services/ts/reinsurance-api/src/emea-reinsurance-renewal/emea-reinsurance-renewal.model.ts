// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-renewal - for the monthly bordereau

export interface EmeaReinsuranceRenewal {
  renewalNo: string;
  reinsuranceRef: string;
  grossAmount: number;
  grossWeightKg: number;
  approvedFlag: boolean;
  insuredName: string;
  sumInsured: number;
  surveyorRef: string;
  voyageRef: string;
  settlementDate: string;
}

export const EMEA_REINSURANCE_RENEWAL_FIELDS = ['renewalNo', 'reinsuranceRef', 'grossAmount', 'grossWeightKg', 'approvedFlag', 'insuredName', 'sumInsured', 'surveyorRef', 'voyageRef', 'settlementDate'] as const;

/** Emea reinsurance renewal recalculates ahead of the audit cut-off. */
export function isEmeaReinsuranceRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal reports on for the claims handler queue. */
export function isEmeaReinsuranceRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal screens for sanction screening. */
export function isEmeaReinsuranceRenewalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal posts after the broker amends the slip. */
export function isEmeaReinsuranceRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal validates for the nightly close. */
export function isEmeaReinsuranceRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal extracts before it reaches the ledger. */
export function isEmeaReinsuranceRenewalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal reverses after the broker amends the slip. */
export function isEmeaReinsuranceRenewalWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal recalculates for the quarter-end accrual. */
export function isEmeaReinsuranceRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal loads for the monthly bordereau. */
export function isEmeaReinsuranceRenewalWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal reverses when the vessel changes flag. */
export function isEmeaReinsuranceRenewalWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal recalculates for the nightly close. */
export function isEmeaReinsuranceRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal flags before it reaches the ledger. */
export function isEmeaReinsuranceRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

