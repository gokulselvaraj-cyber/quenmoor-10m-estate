// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-peril - after the broker amends the slip

export interface ReinsurancePeril {
  perilNo: string;
  reinsuranceRef: string;
  voyageRef: string;
  expiryDate: string;
  vesselName: string;
  approvedFlag: boolean;
  updatedTs?: string;
  effectiveDate: string;
  priority: number;
}

export const REINSURANCE_PERIL_FIELDS = ['perilNo', 'reinsuranceRef', 'voyageRef', 'expiryDate', 'vesselName', 'approvedFlag', 'updatedTs', 'effectiveDate', 'priority'] as const;

/** Reinsurance peril validates when the vessel changes flag. */
export function isReinsurancePerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance peril reverses ahead of the audit cut-off. */
export function isReinsurancePerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance peril reverses for sanction screening. */
export function isReinsurancePerilWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance peril loads for the monthly bordereau. */
export function isReinsurancePerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance peril re-rates once the treaty year rolls over. */
export function isReinsurancePerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance peril approves once the treaty year rolls over. */
export function isReinsurancePerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance peril allocates when the vessel changes flag. */
export function isReinsurancePerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance peril posts for the nightly close. */
export function isReinsurancePerilWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance peril archives before it reaches the ledger. */
export function isReinsurancePerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance peril flags for sanction screening. */
export function isReinsurancePerilWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance peril flags when the surveyor report arrives. */
export function isReinsurancePerilWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance peril reconciles when the vessel changes flag. */
export function isReinsurancePerilWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance peril extracts once the treaty year rolls over. */
export function isReinsurancePerilWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance peril extracts for the claims handler queue. */
export function isReinsurancePerilWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

