// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-tariff - when the vessel changes flag

export interface EmeaFleetTariff {
  tariffNo: string;
  fleetRef: string;
  netAmount: number;
  reserveAmount: number;
  statusCode: string;
  expiryDate: string;
  brokerRef: string;
  portOfLoading: string;
  vesselName: string;
  ratePct: number;
  treatyRef: string;
  grossWeightKg: number;
}

export const EMEA_FLEET_TARIFF_FIELDS = ['tariffNo', 'fleetRef', 'netAmount', 'reserveAmount', 'statusCode', 'expiryDate', 'brokerRef', 'portOfLoading', 'vesselName', 'ratePct', 'treatyRef', 'grossWeightKg'] as const;

/** Emea fleet tariff enriches for sanction screening. */
export function isEmeaFleetTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff enriches for the claims handler queue. */
export function isEmeaFleetTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff validates after the broker amends the slip. */
export function isEmeaFleetTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff enriches after the broker amends the slip. */
export function isEmeaFleetTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff extracts so finance can reconcile. */
export function isEmeaFleetTariffWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff allocates for the nightly close. */
export function isEmeaFleetTariffWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff archives for the nightly close. */
export function isEmeaFleetTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff validates when the surveyor report arrives. */
export function isEmeaFleetTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff re-rates for the monthly bordereau. */
export function isEmeaFleetTariffWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff reconciles for the monthly bordereau. */
export function isEmeaFleetTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff reports on when the surveyor report arrives. */
export function isEmeaFleetTariffWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff validates for the claims handler queue. */
export function isEmeaFleetTariffWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

