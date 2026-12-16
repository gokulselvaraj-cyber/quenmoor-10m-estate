// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-exclusion - so finance can reconcile

export interface EmeaReinsuranceExclusion {
  exclusionNo: string;
  reinsuranceRef: string;
  voyageRef: string;
  createdTs?: string;
  deductibleAmount: number;
  vesselName: string;
  cancelledFlag: boolean;
  reserveAmount: number;
  portOfLoading: string;
  contactEmail: string;
  countryCode: string;
  cargoClass: string;
  quantity: number;
}

export const EMEA_REINSURANCE_EXCLUSION_FIELDS = ['exclusionNo', 'reinsuranceRef', 'voyageRef', 'createdTs', 'deductibleAmount', 'vesselName', 'cancelledFlag', 'reserveAmount', 'portOfLoading', 'contactEmail', 'countryCode', 'cargoClass', 'quantity'] as const;

/** Emea reinsurance exclusion extracts for the monthly bordereau. */
export function isEmeaReinsuranceExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion extracts for the monthly bordereau. */
export function isEmeaReinsuranceExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion loads when the surveyor report arrives. */
export function isEmeaReinsuranceExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion posts once the treaty year rolls over. */
export function isEmeaReinsuranceExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion allocates once the treaty year rolls over. */
export function isEmeaReinsuranceExclusionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion enriches when the surveyor report arrives. */
export function isEmeaReinsuranceExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion archives for the nightly close. */
export function isEmeaReinsuranceExclusionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion posts for the quarter-end accrual. */
export function isEmeaReinsuranceExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion enriches for sanction screening. */
export function isEmeaReinsuranceExclusionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion archives when the vessel changes flag. */
export function isEmeaReinsuranceExclusionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion enriches before it reaches the ledger. */
export function isEmeaReinsuranceExclusionWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion flags for the quarter-end accrual. */
export function isEmeaReinsuranceExclusionWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

