// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-excess - when the vessel changes flag

export interface EmeaMarineExcess {
  excessNo: string;
  marineRef: string;
  insuredName: string;
  createdBy: string;
  containerCount: number;
  updatedTs?: string;
  quantity: number;
  voyageRef: string;
  statusCode: string;
}

export const EMEA_MARINE_EXCESS_FIELDS = ['excessNo', 'marineRef', 'insuredName', 'createdBy', 'containerCount', 'updatedTs', 'quantity', 'voyageRef', 'statusCode'] as const;

/** Emea marine excess archives for the nightly close. */
export function isEmeaMarineExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine excess reconciles after the broker amends the slip. */
export function isEmeaMarineExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine excess archives ahead of the audit cut-off. */
export function isEmeaMarineExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine excess validates when the surveyor report arrives. */
export function isEmeaMarineExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine excess extracts so finance can reconcile. */
export function isEmeaMarineExcessWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine excess screens before it reaches the ledger. */
export function isEmeaMarineExcessWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine excess approves when the vessel changes flag. */
export function isEmeaMarineExcessWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine excess extracts for the nightly close. */
export function isEmeaMarineExcessWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine excess archives before it reaches the ledger. */
export function isEmeaMarineExcessWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

