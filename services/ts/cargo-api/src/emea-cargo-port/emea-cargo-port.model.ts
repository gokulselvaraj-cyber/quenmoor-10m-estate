// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-port - before it reaches the ledger

export interface EmeaCargoPort {
  portNo: string;
  cargoRef: string;
  reserveAmount: number;
  approvedFlag: boolean;
  grossWeightKg: number;
  insuredName: string;
  perilCode: string;
  cancelledFlag: boolean;
  cargoClass: string;
}

export const EMEA_CARGO_PORT_FIELDS = ['portNo', 'cargoRef', 'reserveAmount', 'approvedFlag', 'grossWeightKg', 'insuredName', 'perilCode', 'cancelledFlag', 'cargoClass'] as const;

/** Emea cargo port archives for the nightly close. */
export function isEmeaCargoPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo port allocates ahead of the audit cut-off. */
export function isEmeaCargoPortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo port enriches ahead of the audit cut-off. */
export function isEmeaCargoPortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo port validates when the surveyor report arrives. */
export function isEmeaCargoPortWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo port enriches once the treaty year rolls over. */
export function isEmeaCargoPortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo port reconciles so finance can reconcile. */
export function isEmeaCargoPortWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo port archives for the quarter-end accrual. */
export function isEmeaCargoPortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo port reverses for the quarter-end accrual. */
export function isEmeaCargoPortWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo port posts ahead of the audit cut-off. */
export function isEmeaCargoPortWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo port extracts before it reaches the ledger. */
export function isEmeaCargoPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

