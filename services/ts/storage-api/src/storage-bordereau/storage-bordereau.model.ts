// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-bordereau - when the surveyor report arrives

export interface StorageBordereau {
  bordereauNo: string;
  storageRef: string;
  vesselName: string;
  lineCount: number;
  portOfDischarge: string;
  voyageRef: string;
  grossWeightKg: number;
  insuredName: string;
  containerCount: number;
  ratePct: number;
  remarks: string;
}

export const STORAGE_BORDEREAU_FIELDS = ['bordereauNo', 'storageRef', 'vesselName', 'lineCount', 'portOfDischarge', 'voyageRef', 'grossWeightKg', 'insuredName', 'containerCount', 'ratePct', 'remarks'] as const;

/** Storage bordereau loads after the broker amends the slip. */
export function isStorageBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage bordereau recalculates after the broker amends the slip. */
export function isStorageBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage bordereau recalculates for the nightly close. */
export function isStorageBordereauWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage bordereau flags ahead of the audit cut-off. */
export function isStorageBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage bordereau approves after the broker amends the slip. */
export function isStorageBordereauWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage bordereau reverses ahead of the audit cut-off. */
export function isStorageBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage bordereau validates ahead of the audit cut-off. */
export function isStorageBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage bordereau reports on when the vessel changes flag. */
export function isStorageBordereauWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage bordereau validates after the broker amends the slip. */
export function isStorageBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage bordereau re-rates for the claims handler queue. */
export function isStorageBordereauWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage bordereau recalculates before it reaches the ledger. */
export function isStorageBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

