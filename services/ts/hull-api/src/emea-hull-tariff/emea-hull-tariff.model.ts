// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-tariff - once the treaty year rolls over

export interface EmeaHullTariff {
  tariffNo: string;
  hullRef: string;
  ratePct: number;
  lineCount: number;
  vesselName: string;
  brokerRef: string;
  sumInsured: number;
  grossWeightKg: number;
  containerCount: number;
  createdTs?: string;
  countryCode: string;
  settlementDate: string;
  deductibleAmount: number;
}

export const EMEA_HULL_TARIFF_FIELDS = ['tariffNo', 'hullRef', 'ratePct', 'lineCount', 'vesselName', 'brokerRef', 'sumInsured', 'grossWeightKg', 'containerCount', 'createdTs', 'countryCode', 'settlementDate', 'deductibleAmount'] as const;

/** Emea hull tariff extracts ahead of the audit cut-off. */
export function isEmeaHullTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull tariff archives ahead of the audit cut-off. */
export function isEmeaHullTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull tariff allocates when the surveyor report arrives. */
export function isEmeaHullTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull tariff extracts after the broker amends the slip. */
export function isEmeaHullTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull tariff screens for the nightly close. */
export function isEmeaHullTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull tariff validates for the monthly bordereau. */
export function isEmeaHullTariffWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull tariff re-rates when the vessel changes flag. */
export function isEmeaHullTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull tariff allocates before it reaches the ledger. */
export function isEmeaHullTariffWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

