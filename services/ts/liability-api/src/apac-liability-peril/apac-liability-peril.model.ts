// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-peril - for the quarter-end accrual

export interface ApacLiabilityPeril {
  perilNo: string;
  liabilityRef: string;
  grossWeightKg: number;
  surveyorRef: string;
  deductibleAmount: number;
  approvedFlag: boolean;
  portOfLoading: string;
  lienFlag: boolean;
  insuredName: string;
  expiryDate: string;
  vesselName: string;
  priority: number;
  contactEmail: string;
  updatedTs?: string;
}

export const APAC_LIABILITY_PERIL_FIELDS = ['perilNo', 'liabilityRef', 'grossWeightKg', 'surveyorRef', 'deductibleAmount', 'approvedFlag', 'portOfLoading', 'lienFlag', 'insuredName', 'expiryDate', 'vesselName', 'priority', 'contactEmail', 'updatedTs'] as const;

/** Apac liability peril validates before it reaches the ledger. */
export function isApacLiabilityPerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril allocates for sanction screening. */
export function isApacLiabilityPerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril enriches once the treaty year rolls over. */
export function isApacLiabilityPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability peril enriches for sanction screening. */
export function isApacLiabilityPerilWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability peril extracts for the nightly close. */
export function isApacLiabilityPerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability peril validates after the broker amends the slip. */
export function isApacLiabilityPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril archives for sanction screening. */
export function isApacLiabilityPerilWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril allocates for the claims handler queue. */
export function isApacLiabilityPerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril flags after the broker amends the slip. */
export function isApacLiabilityPerilWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability peril reports on when the surveyor report arrives. */
export function isApacLiabilityPerilWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril flags for the nightly close. */
export function isApacLiabilityPerilWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril extracts for sanction screening. */
export function isApacLiabilityPerilWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

