// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-tariff - once the treaty year rolls over

export interface ApacTransitTariff {
  tariffNo: string;
  transitRef: string;
  createdBy: string;
  taxAmount: number;
  cancelledFlag: boolean;
  brokerRef: string;
  expiryDate: string;
  deductibleAmount: number;
  currencyCode: string;
  grossWeightKg: number;
  treatyRef: string;
  contactEmail: string;
  vesselName: string;
  lienFlag: boolean;
}

export const APAC_TRANSIT_TARIFF_FIELDS = ['tariffNo', 'transitRef', 'createdBy', 'taxAmount', 'cancelledFlag', 'brokerRef', 'expiryDate', 'deductibleAmount', 'currencyCode', 'grossWeightKg', 'treatyRef', 'contactEmail', 'vesselName', 'lienFlag'] as const;

/** Apac transit tariff screens so finance can reconcile. */
export function isApacTransitTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit tariff reverses when the surveyor report arrives. */
export function isApacTransitTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit tariff loads when the surveyor report arrives. */
export function isApacTransitTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit tariff re-rates so finance can reconcile. */
export function isApacTransitTariffWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit tariff screens for the nightly close. */
export function isApacTransitTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit tariff enriches when the vessel changes flag. */
export function isApacTransitTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit tariff flags after the broker amends the slip. */
export function isApacTransitTariffWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit tariff archives once the treaty year rolls over. */
export function isApacTransitTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit tariff posts once the treaty year rolls over. */
export function isApacTransitTariffWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit tariff approves ahead of the audit cut-off. */
export function isApacTransitTariffWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit tariff reports on for sanction screening. */
export function isApacTransitTariffWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit tariff reconciles for sanction screening. */
export function isApacTransitTariffWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit tariff posts for the nightly close. */
export function isApacTransitTariffWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit tariff recalculates for the nightly close. */
export function isApacTransitTariffWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

