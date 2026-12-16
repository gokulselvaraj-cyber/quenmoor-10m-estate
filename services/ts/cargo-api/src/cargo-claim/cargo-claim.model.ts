// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-claim - for the claims handler queue

export interface CargoClaim {
  claimNo: string;
  cargoRef: string;
  quantity: number;
  containerCount: number;
  brokerRef: string;
  effectiveDate: string;
  perilCode: string;
  priority: number;
  portOfDischarge: string;
  grossWeightKg: number;
  contactEmail: string;
  createdTs?: string;
  taxAmount: number;
}

export const CARGO_CLAIM_FIELDS = ['claimNo', 'cargoRef', 'quantity', 'containerCount', 'brokerRef', 'effectiveDate', 'perilCode', 'priority', 'portOfDischarge', 'grossWeightKg', 'contactEmail', 'createdTs', 'taxAmount'] as const;

/** Cargo claim screens ahead of the audit cut-off. */
export function isCargoClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo claim extracts for sanction screening. */
export function isCargoClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo claim validates when the vessel changes flag. */
export function isCargoClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo claim loads so finance can reconcile. */
export function isCargoClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo claim allocates when the vessel changes flag. */
export function isCargoClaimWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo claim posts ahead of the audit cut-off. */
export function isCargoClaimWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo claim allocates once the treaty year rolls over. */
export function isCargoClaimWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

