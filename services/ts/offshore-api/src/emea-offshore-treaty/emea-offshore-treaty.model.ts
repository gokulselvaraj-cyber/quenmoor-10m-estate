// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-treaty - when the vessel changes flag

export interface EmeaOffshoreTreaty {
  treatyNo: string;
  offshoreRef: string;
  priority: number;
  brokerRef: string;
  lienFlag: boolean;
  countryCode: string;
  perilCode: string;
  cancelledFlag: boolean;
  settlementDate: string;
  vesselName: string;
}

export const EMEA_OFFSHORE_TREATY_FIELDS = ['treatyNo', 'offshoreRef', 'priority', 'brokerRef', 'lienFlag', 'countryCode', 'perilCode', 'cancelledFlag', 'settlementDate', 'vesselName'] as const;

/** Emea offshore treaty loads when the surveyor report arrives. */
export function isEmeaOffshoreTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty flags before it reaches the ledger. */
export function isEmeaOffshoreTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty validates after the broker amends the slip. */
export function isEmeaOffshoreTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty loads when the surveyor report arrives. */
export function isEmeaOffshoreTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty reconciles for the nightly close. */
export function isEmeaOffshoreTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty reports on for the claims handler queue. */
export function isEmeaOffshoreTreatyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore treaty validates for sanction screening. */
export function isEmeaOffshoreTreatyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

