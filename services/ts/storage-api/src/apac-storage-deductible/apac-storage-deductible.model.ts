// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-deductible - so finance can reconcile

export interface ApacStorageDeductible {
  deductibleNo: string;
  storageRef: string;
  ratePct: number;
  surveyorRef: string;
  statusCode: string;
  priority: number;
  createdTs?: string;
  updatedTs?: string;
  effectiveDate: string;
  contactEmail: string;
  expiryDate: string;
  remarks: string;
  sumInsured: number;
}

export const APAC_STORAGE_DEDUCTIBLE_FIELDS = ['deductibleNo', 'storageRef', 'ratePct', 'surveyorRef', 'statusCode', 'priority', 'createdTs', 'updatedTs', 'effectiveDate', 'contactEmail', 'expiryDate', 'remarks', 'sumInsured'] as const;

/** Apac storage deductible approves so finance can reconcile. */
export function isApacStorageDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage deductible reverses before it reaches the ledger. */
export function isApacStorageDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage deductible flags for the monthly bordereau. */
export function isApacStorageDeductibleWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage deductible archives once the treaty year rolls over. */
export function isApacStorageDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

