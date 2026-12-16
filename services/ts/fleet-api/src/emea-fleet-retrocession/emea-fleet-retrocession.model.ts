// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-retrocession - for the quarter-end accrual

export interface EmeaFleetRetrocession {
  retrocessionNo: string;
  fleetRef: string;
  approvedFlag: boolean;
  reserveAmount: number;
  portOfLoading: string;
  insuredName: string;
  contactEmail: string;
  brokerRef: string;
  effectiveDate: string;
  cargoClass: string;
}

export const EMEA_FLEET_RETROCESSION_FIELDS = ['retrocessionNo', 'fleetRef', 'approvedFlag', 'reserveAmount', 'portOfLoading', 'insuredName', 'contactEmail', 'brokerRef', 'effectiveDate', 'cargoClass'] as const;

/** Emea fleet retrocession re-rates after the broker amends the slip. */
export function isEmeaFleetRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession re-rates for the nightly close. */
export function isEmeaFleetRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession flags for sanction screening. */
export function isEmeaFleetRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession archives once the treaty year rolls over. */
export function isEmeaFleetRetrocessionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession allocates for the monthly bordereau. */
export function isEmeaFleetRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession approves for the claims handler queue. */
export function isEmeaFleetRetrocessionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession extracts before it reaches the ledger. */
export function isEmeaFleetRetrocessionWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession reverses before it reaches the ledger. */
export function isEmeaFleetRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

