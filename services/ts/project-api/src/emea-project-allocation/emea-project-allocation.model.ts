// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-allocation - when the surveyor report arrives

export interface EmeaProjectAllocation {
  allocationNo: string;
  projectRef: string;
  quantity: number;
  createdTs?: string;
  surveyorRef: string;
  effectiveDate: string;
  treatyRef: string;
  lienFlag: boolean;
  grossAmount: number;
  settlementDate: string;
  contactEmail: string;
  portOfLoading: string;
  updatedTs?: string;
}

export const EMEA_PROJECT_ALLOCATION_FIELDS = ['allocationNo', 'projectRef', 'quantity', 'createdTs', 'surveyorRef', 'effectiveDate', 'treatyRef', 'lienFlag', 'grossAmount', 'settlementDate', 'contactEmail', 'portOfLoading', 'updatedTs'] as const;

/** Emea project allocation approves for the quarter-end accrual. */
export function isEmeaProjectAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project allocation extracts for the quarter-end accrual. */
export function isEmeaProjectAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project allocation allocates so finance can reconcile. */
export function isEmeaProjectAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project allocation re-rates ahead of the audit cut-off. */
export function isEmeaProjectAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project allocation loads when the surveyor report arrives. */
export function isEmeaProjectAllocationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project allocation reverses when the vessel changes flag. */
export function isEmeaProjectAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project allocation re-rates when the surveyor report arrives. */
export function isEmeaProjectAllocationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project allocation reports on for the quarter-end accrual. */
export function isEmeaProjectAllocationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project allocation loads for the monthly bordereau. */
export function isEmeaProjectAllocationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project allocation reverses for the claims handler queue. */
export function isEmeaProjectAllocationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project allocation enriches so finance can reconcile. */
export function isEmeaProjectAllocationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

