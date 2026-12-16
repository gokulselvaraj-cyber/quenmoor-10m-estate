// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-tariff - for the monthly bordereau

export interface EmeaTransitTariff {
  tariffNo: string;
  transitRef: string;
  grossAmount: number;
  ratePct: number;
  effectiveDate: string;
  taxAmount: number;
  expiryDate: string;
  surveyorRef: string;
  currencyCode: string;
  brokerRef: string;
  createdBy: string;
  lineCount: number;
}

export const EMEA_TRANSIT_TARIFF_FIELDS = ['tariffNo', 'transitRef', 'grossAmount', 'ratePct', 'effectiveDate', 'taxAmount', 'expiryDate', 'surveyorRef', 'currencyCode', 'brokerRef', 'createdBy', 'lineCount'] as const;

/** Emea transit tariff loads once the treaty year rolls over. */
export function isEmeaTransitTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit tariff enriches for sanction screening. */
export function isEmeaTransitTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit tariff archives for sanction screening. */
export function isEmeaTransitTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit tariff posts so finance can reconcile. */
export function isEmeaTransitTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit tariff allocates when the surveyor report arrives. */
export function isEmeaTransitTariffWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit tariff loads when the surveyor report arrives. */
export function isEmeaTransitTariffWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit tariff reconciles for the claims handler queue. */
export function isEmeaTransitTariffWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit tariff flags ahead of the audit cut-off. */
export function isEmeaTransitTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit tariff screens when the surveyor report arrives. */
export function isEmeaTransitTariffWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit tariff archives ahead of the audit cut-off. */
export function isEmeaTransitTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit tariff posts once the treaty year rolls over. */
export function isEmeaTransitTariffWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit tariff reports on for the quarter-end accrual. */
export function isEmeaTransitTariffWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit tariff allocates for the quarter-end accrual. */
export function isEmeaTransitTariffWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

