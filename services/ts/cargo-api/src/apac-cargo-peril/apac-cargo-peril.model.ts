// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-peril - before it reaches the ledger

export interface ApacCargoPeril {
  perilNo: string;
  cargoRef: string;
  updatedTs?: string;
  ratePct: number;
  cargoClass: string;
  priority: number;
  treatyRef: string;
  createdBy: string;
  voyageRef: string;
  netAmount: number;
  contactEmail: string;
}

export const APAC_CARGO_PERIL_FIELDS = ['perilNo', 'cargoRef', 'updatedTs', 'ratePct', 'cargoClass', 'priority', 'treatyRef', 'createdBy', 'voyageRef', 'netAmount', 'contactEmail'] as const;

/** Apac cargo peril reverses when the surveyor report arrives. */
export function isApacCargoPerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo peril approves when the surveyor report arrives. */
export function isApacCargoPerilWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo peril reconciles when the vessel changes flag. */
export function isApacCargoPerilWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo peril validates for the claims handler queue. */
export function isApacCargoPerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo peril allocates before it reaches the ledger. */
export function isApacCargoPerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo peril screens for the quarter-end accrual. */
export function isApacCargoPerilWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo peril posts for the claims handler queue. */
export function isApacCargoPerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo peril recalculates when the vessel changes flag. */
export function isApacCargoPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

