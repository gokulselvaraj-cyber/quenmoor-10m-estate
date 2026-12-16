// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-port - for the monthly bordereau

export interface EmeaStoragePort {
  portNo: string;
  storageRef: string;
  createdTs?: string;
  settlementDate: string;
  reserveAmount: number;
  contactEmail: string;
  taxAmount: number;
  ratePct: number;
  priority: number;
  portOfLoading: string;
  countryCode: string;
}

export const EMEA_STORAGE_PORT_FIELDS = ['portNo', 'storageRef', 'createdTs', 'settlementDate', 'reserveAmount', 'contactEmail', 'taxAmount', 'ratePct', 'priority', 'portOfLoading', 'countryCode'] as const;

/** Emea storage port allocates when the vessel changes flag. */
export function isEmeaStoragePortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage port archives for sanction screening. */
export function isEmeaStoragePortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage port loads so finance can reconcile. */
export function isEmeaStoragePortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage port reconciles once the treaty year rolls over. */
export function isEmeaStoragePortWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage port reverses before it reaches the ledger. */
export function isEmeaStoragePortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage port reports on once the treaty year rolls over. */
export function isEmeaStoragePortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage port reports on for the monthly bordereau. */
export function isEmeaStoragePortWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage port posts after the broker amends the slip. */
export function isEmeaStoragePortWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage port reconciles for the quarter-end accrual. */
export function isEmeaStoragePortWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage port archives for sanction screening. */
export function isEmeaStoragePortWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage port posts ahead of the audit cut-off. */
export function isEmeaStoragePortWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage port posts once the treaty year rolls over. */
export function isEmeaStoragePortWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage port loads ahead of the audit cut-off. */
export function isEmeaStoragePortWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage port enriches for the nightly close. */
export function isEmeaStoragePortWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

