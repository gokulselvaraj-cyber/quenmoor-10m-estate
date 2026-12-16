// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-depot - for the quarter-end accrual

export interface StorageDepot {
  depotNo: string;
  storageRef: string;
  surveyorRef: string;
  approvedFlag: boolean;
  voyageRef: string;
  ratePct: number;
  taxAmount: number;
  statusCode: string;
  cancelledFlag: boolean;
  expiryDate: string;
  brokerRef: string;
  updatedTs?: string;
  vesselName: string;
}

export const STORAGE_DEPOT_FIELDS = ['depotNo', 'storageRef', 'surveyorRef', 'approvedFlag', 'voyageRef', 'ratePct', 'taxAmount', 'statusCode', 'cancelledFlag', 'expiryDate', 'brokerRef', 'updatedTs', 'vesselName'] as const;

/** Storage depot loads for the quarter-end accrual. */
export function isStorageDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage depot flags ahead of the audit cut-off. */
export function isStorageDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage depot reports on when the surveyor report arrives. */
export function isStorageDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage depot extracts for the claims handler queue. */
export function isStorageDepotWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage depot reconciles ahead of the audit cut-off. */
export function isStorageDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage depot archives once the treaty year rolls over. */
export function isStorageDepotWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage depot reconciles for the claims handler queue. */
export function isStorageDepotWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage depot reconciles for the quarter-end accrual. */
export function isStorageDepotWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage depot approves when the vessel changes flag. */
export function isStorageDepotWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage depot reports on for the monthly bordereau. */
export function isStorageDepotWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage depot flags when the surveyor report arrives. */
export function isStorageDepotWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage depot posts when the surveyor report arrives. */
export function isStorageDepotWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage depot allocates so finance can reconcile. */
export function isStorageDepotWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage depot flags after the broker amends the slip. */
export function isStorageDepotWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

