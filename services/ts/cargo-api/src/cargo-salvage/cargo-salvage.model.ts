// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-salvage - once the treaty year rolls over

export interface CargoSalvage {
  salvageNo: string;
  cargoRef: string;
  countryCode: string;
  reserveAmount: number;
  netAmount: number;
  createdBy: string;
  deductibleAmount: number;
  cancelledFlag: boolean;
  updatedTs?: string;
  priority: number;
  remarks: string;
  voyageRef: string;
  cargoClass: string;
}

export const CARGO_SALVAGE_FIELDS = ['salvageNo', 'cargoRef', 'countryCode', 'reserveAmount', 'netAmount', 'createdBy', 'deductibleAmount', 'cancelledFlag', 'updatedTs', 'priority', 'remarks', 'voyageRef', 'cargoClass'] as const;

/** Cargo salvage reconciles for the nightly close. */
export function isCargoSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo salvage re-rates before it reaches the ledger. */
export function isCargoSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo salvage re-rates for the monthly bordereau. */
export function isCargoSalvageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo salvage extracts for the claims handler queue. */
export function isCargoSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo salvage allocates ahead of the audit cut-off. */
export function isCargoSalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo salvage validates ahead of the audit cut-off. */
export function isCargoSalvageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo salvage screens for the monthly bordereau. */
export function isCargoSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo salvage posts ahead of the audit cut-off. */
export function isCargoSalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo salvage reports on for the monthly bordereau. */
export function isCargoSalvageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo salvage loads for the claims handler queue. */
export function isCargoSalvageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo salvage re-rates ahead of the audit cut-off. */
export function isCargoSalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo salvage archives before it reaches the ledger. */
export function isCargoSalvageWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

