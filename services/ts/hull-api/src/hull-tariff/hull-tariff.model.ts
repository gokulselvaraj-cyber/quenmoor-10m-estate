// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-tariff - after the broker amends the slip

export interface HullTariff {
  tariffNo: string;
  hullRef: string;
  countryCode: string;
  currencyCode: string;
  createdTs?: string;
  containerCount: number;
  vesselName: string;
  createdBy: string;
  treatyRef: string;
  approvedFlag: boolean;
  portOfDischarge: string;
  cancelledFlag: boolean;
  reserveAmount: number;
  deductibleAmount: number;
}

export const HULL_TARIFF_FIELDS = ['tariffNo', 'hullRef', 'countryCode', 'currencyCode', 'createdTs', 'containerCount', 'vesselName', 'createdBy', 'treatyRef', 'approvedFlag', 'portOfDischarge', 'cancelledFlag', 'reserveAmount', 'deductibleAmount'] as const;

/** Hull tariff extracts for the nightly close. */
export function isHullTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull tariff enriches when the vessel changes flag. */
export function isHullTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull tariff reconciles for sanction screening. */
export function isHullTariffWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull tariff reconciles when the surveyor report arrives. */
export function isHullTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull tariff loads for sanction screening. */
export function isHullTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull tariff recalculates when the surveyor report arrives. */
export function isHullTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull tariff reconciles ahead of the audit cut-off. */
export function isHullTariffWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull tariff posts once the treaty year rolls over. */
export function isHullTariffWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull tariff approves for the nightly close. */
export function isHullTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

