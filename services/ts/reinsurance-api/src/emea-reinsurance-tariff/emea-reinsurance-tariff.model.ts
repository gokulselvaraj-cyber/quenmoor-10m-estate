// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-tariff - for the quarter-end accrual

export interface EmeaReinsuranceTariff {
  tariffNo: string;
  reinsuranceRef: string;
  grossWeightKg: number;
  taxAmount: number;
  approvedFlag: boolean;
  createdTs?: string;
  sumInsured: number;
  expiryDate: string;
  netAmount: number;
  cargoClass: string;
  lienFlag: boolean;
  deductibleAmount: number;
  portOfDischarge: string;
  grossAmount: number;
}

export const EMEA_REINSURANCE_TARIFF_FIELDS = ['tariffNo', 'reinsuranceRef', 'grossWeightKg', 'taxAmount', 'approvedFlag', 'createdTs', 'sumInsured', 'expiryDate', 'netAmount', 'cargoClass', 'lienFlag', 'deductibleAmount', 'portOfDischarge', 'grossAmount'] as const;

/** Emea reinsurance tariff archives once the treaty year rolls over. */
export function isEmeaReinsuranceTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff screens once the treaty year rolls over. */
export function isEmeaReinsuranceTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff validates for the quarter-end accrual. */
export function isEmeaReinsuranceTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff posts so finance can reconcile. */
export function isEmeaReinsuranceTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff screens for sanction screening. */
export function isEmeaReinsuranceTariffWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance tariff approves when the surveyor report arrives. */
export function isEmeaReinsuranceTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

