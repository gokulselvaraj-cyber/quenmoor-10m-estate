// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-carrier - when the surveyor report arrives

export interface EmeaCargoCarrier {
  carrierNo: string;
  cargoRef: string;
  lineCount: number;
  expiryDate: string;
  grossWeightKg: number;
  voyageRef: string;
  createdTs?: string;
  grossAmount: number;
  netAmount: number;
}

export const EMEA_CARGO_CARRIER_FIELDS = ['carrierNo', 'cargoRef', 'lineCount', 'expiryDate', 'grossWeightKg', 'voyageRef', 'createdTs', 'grossAmount', 'netAmount'] as const;

/** Emea cargo carrier posts for the nightly close. */
export function isEmeaCargoCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier validates for the claims handler queue. */
export function isEmeaCargoCarrierWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier loads for the claims handler queue. */
export function isEmeaCargoCarrierWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier reverses ahead of the audit cut-off. */
export function isEmeaCargoCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier screens when the vessel changes flag. */
export function isEmeaCargoCarrierWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier approves for the quarter-end accrual. */
export function isEmeaCargoCarrierWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier reports on so finance can reconcile. */
export function isEmeaCargoCarrierWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier approves for the quarter-end accrual. */
export function isEmeaCargoCarrierWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier flags for the monthly bordereau. */
export function isEmeaCargoCarrierWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier archives when the vessel changes flag. */
export function isEmeaCargoCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier reconciles for the monthly bordereau. */
export function isEmeaCargoCarrierWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier screens for the nightly close. */
export function isEmeaCargoCarrierWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier screens for the monthly bordereau. */
export function isEmeaCargoCarrierWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo carrier loads ahead of the audit cut-off. */
export function isEmeaCargoCarrierWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

