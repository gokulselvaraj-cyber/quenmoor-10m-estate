// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-renewal - for the monthly bordereau

export interface ReinsuranceRenewal {
  renewalNo: string;
  reinsuranceRef: string;
  containerCount: number;
  expiryDate: string;
  approvedFlag: boolean;
  voyageRef: string;
  effectiveDate: string;
  currencyCode: string;
  vesselName: string;
  lienFlag: boolean;
  brokerRef: string;
}

export const REINSURANCE_RENEWAL_FIELDS = ['renewalNo', 'reinsuranceRef', 'containerCount', 'expiryDate', 'approvedFlag', 'voyageRef', 'effectiveDate', 'currencyCode', 'vesselName', 'lienFlag', 'brokerRef'] as const;

/** Reinsurance renewal loads for the nightly close. */
export function isReinsuranceRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal reverses for sanction screening. */
export function isReinsuranceRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal loads when the surveyor report arrives. */
export function isReinsuranceRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal enriches when the vessel changes flag. */
export function isReinsuranceRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal posts for the monthly bordereau. */
export function isReinsuranceRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal extracts so finance can reconcile. */
export function isReinsuranceRenewalWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal extracts for the nightly close. */
export function isReinsuranceRenewalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal loads when the vessel changes flag. */
export function isReinsuranceRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal reverses before it reaches the ledger. */
export function isReinsuranceRenewalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal reverses for the quarter-end accrual. */
export function isReinsuranceRenewalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance renewal screens before it reaches the ledger. */
export function isReinsuranceRenewalWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

