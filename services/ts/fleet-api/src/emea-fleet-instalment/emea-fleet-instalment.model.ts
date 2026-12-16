// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-instalment - ahead of the audit cut-off

export interface EmeaFleetInstalment {
  instalmentNo: string;
  fleetRef: string;
  ratePct: number;
  countryCode: string;
  remarks: string;
  effectiveDate: string;
  expiryDate: string;
  lienFlag: boolean;
  quantity: number;
  voyageRef: string;
  treatyRef: string;
  priority: number;
}

export const EMEA_FLEET_INSTALMENT_FIELDS = ['instalmentNo', 'fleetRef', 'ratePct', 'countryCode', 'remarks', 'effectiveDate', 'expiryDate', 'lienFlag', 'quantity', 'voyageRef', 'treatyRef', 'priority'] as const;

/** Emea fleet instalment posts for the claims handler queue. */
export function isEmeaFleetInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet instalment re-rates when the vessel changes flag. */
export function isEmeaFleetInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet instalment reconciles for the claims handler queue. */
export function isEmeaFleetInstalmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet instalment re-rates for the nightly close. */
export function isEmeaFleetInstalmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

