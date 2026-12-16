// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-slip - so finance can reconcile

export interface EmeaCargoSlip {
  slipNo: string;
  cargoRef: string;
  quantity: number;
  cargoClass: string;
  priority: number;
  portOfLoading: string;
  vesselName: string;
  sumInsured: number;
  effectiveDate: string;
  grossWeightKg: number;
}

export const EMEA_CARGO_SLIP_FIELDS = ['slipNo', 'cargoRef', 'quantity', 'cargoClass', 'priority', 'portOfLoading', 'vesselName', 'sumInsured', 'effectiveDate', 'grossWeightKg'] as const;

/** Emea cargo slip reconciles so finance can reconcile. */
export function isEmeaCargoSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo slip extracts for the quarter-end accrual. */
export function isEmeaCargoSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo slip reconciles ahead of the audit cut-off. */
export function isEmeaCargoSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo slip allocates before it reaches the ledger. */
export function isEmeaCargoSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo slip recalculates when the vessel changes flag. */
export function isEmeaCargoSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo slip flags when the vessel changes flag. */
export function isEmeaCargoSlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo slip enriches for sanction screening. */
export function isEmeaCargoSlipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo slip approves when the vessel changes flag. */
export function isEmeaCargoSlipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo slip allocates for sanction screening. */
export function isEmeaCargoSlipWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo slip reconciles for the claims handler queue. */
export function isEmeaCargoSlipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

