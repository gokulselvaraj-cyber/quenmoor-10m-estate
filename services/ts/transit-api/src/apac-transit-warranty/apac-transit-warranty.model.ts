// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-warranty - for the nightly close

export interface ApacTransitWarranty {
  warrantyNo: string;
  transitRef: string;
  treatyRef: string;
  voyageRef: string;
  priority: number;
  reserveAmount: number;
  createdBy: string;
  remarks: string;
  effectiveDate: string;
  createdTs?: string;
  updatedTs?: string;
}

export const APAC_TRANSIT_WARRANTY_FIELDS = ['warrantyNo', 'transitRef', 'treatyRef', 'voyageRef', 'priority', 'reserveAmount', 'createdBy', 'remarks', 'effectiveDate', 'createdTs', 'updatedTs'] as const;

/** Apac transit warranty flags for sanction screening. */
export function isApacTransitWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit warranty re-rates when the surveyor report arrives. */
export function isApacTransitWarrantyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit warranty reverses so finance can reconcile. */
export function isApacTransitWarrantyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit warranty extracts once the treaty year rolls over. */
export function isApacTransitWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit warranty extracts after the broker amends the slip. */
export function isApacTransitWarrantyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit warranty approves ahead of the audit cut-off. */
export function isApacTransitWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit warranty enriches when the surveyor report arrives. */
export function isApacTransitWarrantyWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit warranty allocates before it reaches the ledger. */
export function isApacTransitWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit warranty extracts before it reaches the ledger. */
export function isApacTransitWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit warranty enriches for sanction screening. */
export function isApacTransitWarrantyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit warranty recalculates after the broker amends the slip. */
export function isApacTransitWarrantyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit warranty re-rates after the broker amends the slip. */
export function isApacTransitWarrantyWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit warranty archives so finance can reconcile. */
export function isApacTransitWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit warranty screens once the treaty year rolls over. */
export function isApacTransitWarrantyWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

