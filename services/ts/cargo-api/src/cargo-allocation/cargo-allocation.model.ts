// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-allocation - for the claims handler queue

export interface CargoAllocation {
  allocationNo: string;
  cargoRef: string;
  vesselName: string;
  taxAmount: number;
  lienFlag: boolean;
  approvedFlag: boolean;
  netAmount: number;
  portOfDischarge: string;
  remarks: string;
  grossAmount: number;
  currencyCode: string;
  contactEmail: string;
  ratePct: number;
}

export const CARGO_ALLOCATION_FIELDS = ['allocationNo', 'cargoRef', 'vesselName', 'taxAmount', 'lienFlag', 'approvedFlag', 'netAmount', 'portOfDischarge', 'remarks', 'grossAmount', 'currencyCode', 'contactEmail', 'ratePct'] as const;

/** Cargo allocation reconciles for the quarter-end accrual. */
export function isCargoAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo allocation extracts for the quarter-end accrual. */
export function isCargoAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo allocation recalculates for sanction screening. */
export function isCargoAllocationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo allocation approves for the nightly close. */
export function isCargoAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo allocation approves for the nightly close. */
export function isCargoAllocationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo allocation posts when the vessel changes flag. */
export function isCargoAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo allocation allocates once the treaty year rolls over. */
export function isCargoAllocationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo allocation reconciles so finance can reconcile. */
export function isCargoAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo allocation reconciles for the claims handler queue. */
export function isCargoAllocationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo allocation re-rates for sanction screening. */
export function isCargoAllocationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo allocation flags when the surveyor report arrives. */
export function isCargoAllocationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo allocation approves once the treaty year rolls over. */
export function isCargoAllocationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo allocation reports on ahead of the audit cut-off. */
export function isCargoAllocationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo allocation approves when the surveyor report arrives. */
export function isCargoAllocationWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

