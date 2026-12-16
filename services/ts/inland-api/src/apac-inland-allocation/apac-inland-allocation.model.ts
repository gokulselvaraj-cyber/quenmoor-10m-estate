// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-allocation - once the treaty year rolls over

export interface ApacInlandAllocation {
  allocationNo: string;
  inlandRef: string;
  remarks: string;
  contactEmail: string;
  perilCode: string;
  deductibleAmount: number;
  insuredName: string;
  sumInsured: number;
  grossWeightKg: number;
  cargoClass: string;
}

export const APAC_INLAND_ALLOCATION_FIELDS = ['allocationNo', 'inlandRef', 'remarks', 'contactEmail', 'perilCode', 'deductibleAmount', 'insuredName', 'sumInsured', 'grossWeightKg', 'cargoClass'] as const;

/** Apac inland allocation loads when the surveyor report arrives. */
export function isApacInlandAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland allocation extracts before it reaches the ledger. */
export function isApacInlandAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland allocation reports on so finance can reconcile. */
export function isApacInlandAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland allocation screens before it reaches the ledger. */
export function isApacInlandAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

