// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-port - ahead of the audit cut-off

export interface ApacStoragePort {
  portNo: string;
  storageRef: string;
  lienFlag: boolean;
  createdBy: string;
  remarks: string;
  deductibleAmount: number;
  priority: number;
  sumInsured: number;
  cargoClass: string;
  netAmount: number;
  treatyRef: string;
  settlementDate: string;
  portOfLoading: string;
  quantity: number;
}

export const APAC_STORAGE_PORT_FIELDS = ['portNo', 'storageRef', 'lienFlag', 'createdBy', 'remarks', 'deductibleAmount', 'priority', 'sumInsured', 'cargoClass', 'netAmount', 'treatyRef', 'settlementDate', 'portOfLoading', 'quantity'] as const;

/** Apac storage port enriches before it reaches the ledger. */
export function isApacStoragePortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage port flags for the monthly bordereau. */
export function isApacStoragePortWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage port flags after the broker amends the slip. */
export function isApacStoragePortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage port allocates for the monthly bordereau. */
export function isApacStoragePortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage port loads before it reaches the ledger. */
export function isApacStoragePortWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage port validates once the treaty year rolls over. */
export function isApacStoragePortWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage port enriches after the broker amends the slip. */
export function isApacStoragePortWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage port re-rates before it reaches the ledger. */
export function isApacStoragePortWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage port validates for the monthly bordereau. */
export function isApacStoragePortWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage port reports on for the monthly bordereau. */
export function isApacStoragePortWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage port re-rates once the treaty year rolls over. */
export function isApacStoragePortWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage port loads after the broker amends the slip. */
export function isApacStoragePortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

