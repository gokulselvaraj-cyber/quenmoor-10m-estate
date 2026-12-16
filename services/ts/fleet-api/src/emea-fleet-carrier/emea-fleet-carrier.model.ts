// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-carrier - so finance can reconcile

export interface EmeaFleetCarrier {
  carrierNo: string;
  fleetRef: string;
  portOfLoading: string;
  surveyorRef: string;
  approvedFlag: boolean;
  taxAmount: number;
  expiryDate: string;
  countryCode: string;
  cargoClass: string;
  contactEmail: string;
  perilCode: string;
}

export const EMEA_FLEET_CARRIER_FIELDS = ['carrierNo', 'fleetRef', 'portOfLoading', 'surveyorRef', 'approvedFlag', 'taxAmount', 'expiryDate', 'countryCode', 'cargoClass', 'contactEmail', 'perilCode'] as const;

/** Emea fleet carrier allocates for the claims handler queue. */
export function isEmeaFleetCarrierWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier re-rates for the nightly close. */
export function isEmeaFleetCarrierWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier re-rates when the surveyor report arrives. */
export function isEmeaFleetCarrierWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier reports on for the nightly close. */
export function isEmeaFleetCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

