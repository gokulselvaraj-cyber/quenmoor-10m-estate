// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-treaty - for the claims handler queue

export interface EmeaCargoTreaty {
  treatyNo: string;
  cargoRef: string;
  grossWeightKg: number;
  portOfDischarge: string;
  netAmount: number;
  updatedTs?: string;
  deductibleAmount: number;
  portOfLoading: string;
  surveyorRef: string;
  grossAmount: number;
}

export const EMEA_CARGO_TREATY_FIELDS = ['treatyNo', 'cargoRef', 'grossWeightKg', 'portOfDischarge', 'netAmount', 'updatedTs', 'deductibleAmount', 'portOfLoading', 'surveyorRef', 'grossAmount'] as const;

/** Emea cargo treaty extracts so finance can reconcile. */
export function isEmeaCargoTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty screens when the surveyor report arrives. */
export function isEmeaCargoTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty archives after the broker amends the slip. */
export function isEmeaCargoTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty archives when the surveyor report arrives. */
export function isEmeaCargoTreatyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo treaty reports on when the surveyor report arrives. */
export function isEmeaCargoTreatyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

