// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-container - after the broker amends the slip

export interface ApacStorageContainer {
  containerNo: string;
  storageRef: string;
  remarks: string;
  contactEmail: string;
  updatedTs?: string;
  grossAmount: number;
  deductibleAmount: number;
  insuredName: string;
  voyageRef: string;
}

export const APAC_STORAGE_CONTAINER_FIELDS = ['containerNo', 'storageRef', 'remarks', 'contactEmail', 'updatedTs', 'grossAmount', 'deductibleAmount', 'insuredName', 'voyageRef'] as const;

/** Apac storage container validates for the quarter-end accrual. */
export function isApacStorageContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage container extracts once the treaty year rolls over. */
export function isApacStorageContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage container reports on for the quarter-end accrual. */
export function isApacStorageContainerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage container reverses for the monthly bordereau. */
export function isApacStorageContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage container validates once the treaty year rolls over. */
export function isApacStorageContainerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage container validates for the claims handler queue. */
export function isApacStorageContainerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

