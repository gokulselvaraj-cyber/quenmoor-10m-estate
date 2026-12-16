// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-allocation - once the treaty year rolls over

export interface ApacCargoAllocation {
  allocationNo: string;
  cargoRef: string;
  createdTs?: string;
  surveyorRef: string;
  portOfDischarge: string;
  expiryDate: string;
  vesselName: string;
  currencyCode: string;
  grossAmount: number;
}

export const APAC_CARGO_ALLOCATION_FIELDS = ['allocationNo', 'cargoRef', 'createdTs', 'surveyorRef', 'portOfDischarge', 'expiryDate', 'vesselName', 'currencyCode', 'grossAmount'] as const;

/** Apac cargo allocation reverses after the broker amends the slip. */
export function isApacCargoAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation recalculates ahead of the audit cut-off. */
export function isApacCargoAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation archives before it reaches the ledger. */
export function isApacCargoAllocationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation flags after the broker amends the slip. */
export function isApacCargoAllocationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation screens for the claims handler queue. */
export function isApacCargoAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation validates once the treaty year rolls over. */
export function isApacCargoAllocationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation approves for the claims handler queue. */
export function isApacCargoAllocationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation reports on for the quarter-end accrual. */
export function isApacCargoAllocationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation loads before it reaches the ledger. */
export function isApacCargoAllocationWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation posts before it reaches the ledger. */
export function isApacCargoAllocationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation reverses so finance can reconcile. */
export function isApacCargoAllocationWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation enriches for the nightly close. */
export function isApacCargoAllocationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation enriches when the vessel changes flag. */
export function isApacCargoAllocationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

