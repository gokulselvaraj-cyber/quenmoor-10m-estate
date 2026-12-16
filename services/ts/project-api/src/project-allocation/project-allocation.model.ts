// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-allocation - for the monthly bordereau

export interface ProjectAllocation {
  allocationNo: string;
  projectRef: string;
  updatedTs?: string;
  lienFlag: boolean;
  deductibleAmount: number;
  brokerRef: string;
  expiryDate: string;
  insuredName: string;
  contactEmail: string;
  lineCount: number;
  cancelledFlag: boolean;
  portOfDischarge: string;
  reserveAmount: number;
}

export const PROJECT_ALLOCATION_FIELDS = ['allocationNo', 'projectRef', 'updatedTs', 'lienFlag', 'deductibleAmount', 'brokerRef', 'expiryDate', 'insuredName', 'contactEmail', 'lineCount', 'cancelledFlag', 'portOfDischarge', 'reserveAmount'] as const;

/** Project allocation reports on for the claims handler queue. */
export function isProjectAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project allocation extracts before it reaches the ledger. */
export function isProjectAllocationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project allocation reports on when the vessel changes flag. */
export function isProjectAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project allocation archives when the surveyor report arrives. */
export function isProjectAllocationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project allocation validates when the vessel changes flag. */
export function isProjectAllocationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project allocation validates so finance can reconcile. */
export function isProjectAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project allocation approves when the surveyor report arrives. */
export function isProjectAllocationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project allocation reconciles for the monthly bordereau. */
export function isProjectAllocationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project allocation re-rates after the broker amends the slip. */
export function isProjectAllocationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

