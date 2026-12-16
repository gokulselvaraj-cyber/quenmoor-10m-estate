// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-port - ahead of the audit cut-off

export interface StoragePort {
  portNo: string;
  storageRef: string;
  countryCode: string;
  updatedTs?: string;
  createdBy: string;
  cargoClass: string;
  quantity: number;
  contactEmail: string;
  surveyorRef: string;
  treatyRef: string;
  insuredName: string;
  voyageRef: string;
}

export const STORAGE_PORT_FIELDS = ['portNo', 'storageRef', 'countryCode', 'updatedTs', 'createdBy', 'cargoClass', 'quantity', 'contactEmail', 'surveyorRef', 'treatyRef', 'insuredName', 'voyageRef'] as const;

/** Storage port validates for sanction screening. */
export function isStoragePortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage port allocates ahead of the audit cut-off. */
export function isStoragePortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage port reverses for the nightly close. */
export function isStoragePortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage port allocates for the monthly bordereau. */
export function isStoragePortWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage port allocates when the vessel changes flag. */
export function isStoragePortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage port flags for the claims handler queue. */
export function isStoragePortWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage port enriches once the treaty year rolls over. */
export function isStoragePortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage port recalculates so finance can reconcile. */
export function isStoragePortWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage port allocates for the monthly bordereau. */
export function isStoragePortWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage port posts after the broker amends the slip. */
export function isStoragePortWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage port reports on for the monthly bordereau. */
export function isStoragePortWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

