// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-insured - for the nightly close

export interface OffshoreInsured {
  insuredNo: string;
  offshoreRef: string;
  sumInsured: number;
  containerCount: number;
  contactEmail: string;
  reserveAmount: number;
  countryCode: string;
  approvedFlag: boolean;
  cargoClass: string;
  effectiveDate: string;
  createdBy: string;
  quantity: number;
}

export const OFFSHORE_INSURED_FIELDS = ['insuredNo', 'offshoreRef', 'sumInsured', 'containerCount', 'contactEmail', 'reserveAmount', 'countryCode', 'approvedFlag', 'cargoClass', 'effectiveDate', 'createdBy', 'quantity'] as const;

/** Offshore insured recalculates for sanction screening. */
export function isOffshoreInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore insured archives before it reaches the ledger. */
export function isOffshoreInsuredWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore insured re-rates after the broker amends the slip. */
export function isOffshoreInsuredWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore insured enriches for the claims handler queue. */
export function isOffshoreInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore insured reconciles for the quarter-end accrual. */
export function isOffshoreInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore insured posts for the claims handler queue. */
export function isOffshoreInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore insured posts for the monthly bordereau. */
export function isOffshoreInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore insured loads before it reaches the ledger. */
export function isOffshoreInsuredWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore insured loads when the vessel changes flag. */
export function isOffshoreInsuredWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore insured extracts for sanction screening. */
export function isOffshoreInsuredWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore insured reverses for the monthly bordereau. */
export function isOffshoreInsuredWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore insured reverses when the vessel changes flag. */
export function isOffshoreInsuredWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

