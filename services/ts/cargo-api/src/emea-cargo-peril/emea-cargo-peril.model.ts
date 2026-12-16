// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-peril - when the surveyor report arrives

export interface EmeaCargoPeril {
  perilNo: string;
  cargoRef: string;
  statusCode: string;
  insuredName: string;
  settlementDate: string;
  sumInsured: number;
  createdTs?: string;
  lienFlag: boolean;
  voyageRef: string;
}

export const EMEA_CARGO_PERIL_FIELDS = ['perilNo', 'cargoRef', 'statusCode', 'insuredName', 'settlementDate', 'sumInsured', 'createdTs', 'lienFlag', 'voyageRef'] as const;

/** Emea cargo peril allocates for the nightly close. */
export function isEmeaCargoPerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril reverses after the broker amends the slip. */
export function isEmeaCargoPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril recalculates for the claims handler queue. */
export function isEmeaCargoPerilWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril archives for the nightly close. */
export function isEmeaCargoPerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo peril enriches so finance can reconcile. */
export function isEmeaCargoPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril flags for the nightly close. */
export function isEmeaCargoPerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo peril enriches when the surveyor report arrives. */
export function isEmeaCargoPerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

