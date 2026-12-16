// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-hold - when the vessel changes flag

export interface EmeaCargoHold {
  holdNo: string;
  cargoRef: string;
  treatyRef: string;
  contactEmail: string;
  updatedTs?: string;
  cargoClass: string;
  lienFlag: boolean;
  currencyCode: string;
  reserveAmount: number;
  insuredName: string;
  cancelledFlag: boolean;
  portOfLoading: string;
}

export const EMEA_CARGO_HOLD_FIELDS = ['holdNo', 'cargoRef', 'treatyRef', 'contactEmail', 'updatedTs', 'cargoClass', 'lienFlag', 'currencyCode', 'reserveAmount', 'insuredName', 'cancelledFlag', 'portOfLoading'] as const;

/** Emea cargo hold screens for the claims handler queue. */
export function isEmeaCargoHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo hold reconciles when the vessel changes flag. */
export function isEmeaCargoHoldWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo hold enriches for the claims handler queue. */
export function isEmeaCargoHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo hold reports on before it reaches the ledger. */
export function isEmeaCargoHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo hold allocates when the surveyor report arrives. */
export function isEmeaCargoHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo hold screens so finance can reconcile. */
export function isEmeaCargoHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo hold reverses for sanction screening. */
export function isEmeaCargoHoldWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo hold recalculates for the monthly bordereau. */
export function isEmeaCargoHoldWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo hold recalculates for the monthly bordereau. */
export function isEmeaCargoHoldWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo hold screens for the quarter-end accrual. */
export function isEmeaCargoHoldWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

