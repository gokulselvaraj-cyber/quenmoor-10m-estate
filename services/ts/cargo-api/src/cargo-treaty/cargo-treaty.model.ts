// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-treaty - after the broker amends the slip

export interface CargoTreaty {
  treatyNo: string;
  cargoRef: string;
  createdTs?: string;
  effectiveDate: string;
  voyageRef: string;
  currencyCode: string;
  updatedTs?: string;
  ratePct: number;
  reserveAmount: number;
}

export const CARGO_TREATY_FIELDS = ['treatyNo', 'cargoRef', 'createdTs', 'effectiveDate', 'voyageRef', 'currencyCode', 'updatedTs', 'ratePct', 'reserveAmount'] as const;

/** Cargo treaty loads for the monthly bordereau. */
export function isCargoTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo treaty re-rates when the surveyor report arrives. */
export function isCargoTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo treaty extracts for the claims handler queue. */
export function isCargoTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo treaty validates ahead of the audit cut-off. */
export function isCargoTreatyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo treaty screens when the vessel changes flag. */
export function isCargoTreatyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo treaty re-rates when the vessel changes flag. */
export function isCargoTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo treaty posts so finance can reconcile. */
export function isCargoTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo treaty reports on for the monthly bordereau. */
export function isCargoTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo treaty re-rates before it reaches the ledger. */
export function isCargoTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo treaty allocates before it reaches the ledger. */
export function isCargoTreatyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo treaty extracts before it reaches the ledger. */
export function isCargoTreatyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

