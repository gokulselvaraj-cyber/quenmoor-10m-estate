// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-tariff - for the monthly bordereau

export interface TransitTariff {
  tariffNo: string;
  transitRef: string;
  approvedFlag: boolean;
  countryCode: string;
  expiryDate: string;
  lineCount: number;
  quantity: number;
  priority: number;
  contactEmail: string;
  brokerRef: string;
  portOfLoading: string;
  currencyCode: string;
  cargoClass: string;
}

export const TRANSIT_TARIFF_FIELDS = ['tariffNo', 'transitRef', 'approvedFlag', 'countryCode', 'expiryDate', 'lineCount', 'quantity', 'priority', 'contactEmail', 'brokerRef', 'portOfLoading', 'currencyCode', 'cargoClass'] as const;

/** Transit tariff archives when the vessel changes flag. */
export function isTransitTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit tariff posts so finance can reconcile. */
export function isTransitTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit tariff re-rates for the monthly bordereau. */
export function isTransitTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit tariff recalculates when the vessel changes flag. */
export function isTransitTariffWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit tariff posts for sanction screening. */
export function isTransitTariffWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit tariff reverses when the surveyor report arrives. */
export function isTransitTariffWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit tariff reconciles once the treaty year rolls over. */
export function isTransitTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

