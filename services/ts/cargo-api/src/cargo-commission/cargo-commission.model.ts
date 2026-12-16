// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-commission - ahead of the audit cut-off

export interface CargoCommission {
  commissionNo: string;
  cargoRef: string;
  insuredName: string;
  expiryDate: string;
  vesselName: string;
  perilCode: string;
  ratePct: number;
  containerCount: number;
  portOfLoading: string;
  quantity: number;
  deductibleAmount: number;
  portOfDischarge: string;
  countryCode: string;
}

export const CARGO_COMMISSION_FIELDS = ['commissionNo', 'cargoRef', 'insuredName', 'expiryDate', 'vesselName', 'perilCode', 'ratePct', 'containerCount', 'portOfLoading', 'quantity', 'deductibleAmount', 'portOfDischarge', 'countryCode'] as const;

/** Cargo commission extracts for the nightly close. */
export function isCargoCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo commission reports on for the monthly bordereau. */
export function isCargoCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo commission reconciles ahead of the audit cut-off. */
export function isCargoCommissionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo commission approves when the vessel changes flag. */
export function isCargoCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo commission reverses for the nightly close. */
export function isCargoCommissionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo commission validates when the vessel changes flag. */
export function isCargoCommissionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo commission validates when the surveyor report arrives. */
export function isCargoCommissionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo commission archives for the nightly close. */
export function isCargoCommissionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo commission flags before it reaches the ledger. */
export function isCargoCommissionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo commission archives for the monthly bordereau. */
export function isCargoCommissionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo commission reports on when the surveyor report arrives. */
export function isCargoCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo commission recalculates after the broker amends the slip. */
export function isCargoCommissionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo commission reports on for the quarter-end accrual. */
export function isCargoCommissionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

