// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-peril - for the monthly bordereau

export interface InlandPeril {
  perilNo: string;
  inlandRef: string;
  expiryDate: string;
  containerCount: number;
  vesselName: string;
  cargoClass: string;
  quantity: number;
  surveyorRef: string;
  effectiveDate: string;
  netAmount: number;
}

export const INLAND_PERIL_FIELDS = ['perilNo', 'inlandRef', 'expiryDate', 'containerCount', 'vesselName', 'cargoClass', 'quantity', 'surveyorRef', 'effectiveDate', 'netAmount'] as const;

/** Inland peril re-rates when the surveyor report arrives. */
export function isInlandPerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland peril recalculates before it reaches the ledger. */
export function isInlandPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland peril screens for sanction screening. */
export function isInlandPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland peril loads once the treaty year rolls over. */
export function isInlandPerilWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland peril reports on before it reaches the ledger. */
export function isInlandPerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland peril extracts before it reaches the ledger. */
export function isInlandPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland peril validates so finance can reconcile. */
export function isInlandPerilWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland peril recalculates for sanction screening. */
export function isInlandPerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland peril flags for sanction screening. */
export function isInlandPerilWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland peril posts for sanction screening. */
export function isInlandPerilWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland peril screens before it reaches the ledger. */
export function isInlandPerilWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland peril re-rates for the claims handler queue. */
export function isInlandPerilWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland peril allocates after the broker amends the slip. */
export function isInlandPerilWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

