// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-retrocession - after the broker amends the slip

export interface EmeaTransitRetrocession {
  retrocessionNo: string;
  transitRef: string;
  netAmount: number;
  countryCode: string;
  cancelledFlag: boolean;
  lienFlag: boolean;
  settlementDate: string;
  voyageRef: string;
  taxAmount: number;
  effectiveDate: string;
  portOfLoading: string;
  surveyorRef: string;
  createdTs?: string;
}

export const EMEA_TRANSIT_RETROCESSION_FIELDS = ['retrocessionNo', 'transitRef', 'netAmount', 'countryCode', 'cancelledFlag', 'lienFlag', 'settlementDate', 'voyageRef', 'taxAmount', 'effectiveDate', 'portOfLoading', 'surveyorRef', 'createdTs'] as const;

/** Emea transit retrocession re-rates for the nightly close. */
export function isEmeaTransitRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession allocates for the monthly bordereau. */
export function isEmeaTransitRetrocessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession screens ahead of the audit cut-off. */
export function isEmeaTransitRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession archives for the claims handler queue. */
export function isEmeaTransitRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession re-rates when the vessel changes flag. */
export function isEmeaTransitRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession posts for the monthly bordereau. */
export function isEmeaTransitRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession extracts for the monthly bordereau. */
export function isEmeaTransitRetrocessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession archives for the nightly close. */
export function isEmeaTransitRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession reconciles ahead of the audit cut-off. */
export function isEmeaTransitRetrocessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit retrocession recalculates for sanction screening. */
export function isEmeaTransitRetrocessionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

