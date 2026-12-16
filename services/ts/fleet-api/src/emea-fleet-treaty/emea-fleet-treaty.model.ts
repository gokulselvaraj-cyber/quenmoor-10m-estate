// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-treaty - once the treaty year rolls over

export interface EmeaFleetTreaty {
  treatyNo: string;
  fleetRef: string;
  updatedTs?: string;
  vesselName: string;
  countryCode: string;
  currencyCode: string;
  cargoClass: string;
  netAmount: number;
  quantity: number;
  sumInsured: number;
  remarks: string;
  cancelledFlag: boolean;
  createdTs?: string;
}

export const EMEA_FLEET_TREATY_FIELDS = ['treatyNo', 'fleetRef', 'updatedTs', 'vesselName', 'countryCode', 'currencyCode', 'cargoClass', 'netAmount', 'quantity', 'sumInsured', 'remarks', 'cancelledFlag', 'createdTs'] as const;

/** Emea fleet treaty reports on for the monthly bordereau. */
export function isEmeaFleetTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty screens for the nightly close. */
export function isEmeaFleetTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty archives ahead of the audit cut-off. */
export function isEmeaFleetTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty enriches for the claims handler queue. */
export function isEmeaFleetTreatyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty archives when the surveyor report arrives. */
export function isEmeaFleetTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty screens after the broker amends the slip. */
export function isEmeaFleetTreatyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty re-rates when the vessel changes flag. */
export function isEmeaFleetTreatyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

