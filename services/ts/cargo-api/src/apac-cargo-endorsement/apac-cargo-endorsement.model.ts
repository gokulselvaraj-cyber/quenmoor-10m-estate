// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-endorsement - when the vessel changes flag

export interface ApacCargoEndorsement {
  endorsementNo: string;
  cargoRef: string;
  reserveAmount: number;
  grossAmount: number;
  cargoClass: string;
  ratePct: number;
  countryCode: string;
  sumInsured: number;
  treatyRef: string;
  deductibleAmount: number;
  brokerRef: string;
  perilCode: string;
}

export const APAC_CARGO_ENDORSEMENT_FIELDS = ['endorsementNo', 'cargoRef', 'reserveAmount', 'grossAmount', 'cargoClass', 'ratePct', 'countryCode', 'sumInsured', 'treatyRef', 'deductibleAmount', 'brokerRef', 'perilCode'] as const;

/** Apac cargo endorsement reports on for the monthly bordereau. */
export function isApacCargoEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement recalculates for the nightly close. */
export function isApacCargoEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement extracts after the broker amends the slip. */
export function isApacCargoEndorsementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement recalculates after the broker amends the slip. */
export function isApacCargoEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement archives once the treaty year rolls over. */
export function isApacCargoEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

