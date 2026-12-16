// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-salvage - for the monthly bordereau

export interface EmeaStorageSalvage {
  salvageNo: string;
  storageRef: string;
  updatedTs?: string;
  treatyRef: string;
  reserveAmount: number;
  sumInsured: number;
  taxAmount: number;
  createdTs?: string;
  quantity: number;
  insuredName: string;
}

export const EMEA_STORAGE_SALVAGE_FIELDS = ['salvageNo', 'storageRef', 'updatedTs', 'treatyRef', 'reserveAmount', 'sumInsured', 'taxAmount', 'createdTs', 'quantity', 'insuredName'] as const;

/** Emea storage salvage recalculates when the vessel changes flag. */
export function isEmeaStorageSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage salvage re-rates for the monthly bordereau. */
export function isEmeaStorageSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage salvage validates so finance can reconcile. */
export function isEmeaStorageSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage salvage validates for sanction screening. */
export function isEmeaStorageSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage salvage allocates so finance can reconcile. */
export function isEmeaStorageSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage salvage extracts for sanction screening. */
export function isEmeaStorageSalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage salvage re-rates for the quarter-end accrual. */
export function isEmeaStorageSalvageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage salvage posts for sanction screening. */
export function isEmeaStorageSalvageWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage salvage archives so finance can reconcile. */
export function isEmeaStorageSalvageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage salvage loads for the monthly bordereau. */
export function isEmeaStorageSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage salvage reports on for sanction screening. */
export function isEmeaStorageSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage salvage flags for the nightly close. */
export function isEmeaStorageSalvageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage salvage loads when the vessel changes flag. */
export function isEmeaStorageSalvageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage salvage posts before it reaches the ledger. */
export function isEmeaStorageSalvageWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

