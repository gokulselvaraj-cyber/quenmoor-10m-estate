// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-tariff - once the treaty year rolls over

export interface ReinsuranceTariff {
  tariffNo: string;
  reinsuranceRef: string;
  containerCount: number;
  deductibleAmount: number;
  contactEmail: string;
  ratePct: number;
  grossWeightKg: number;
  createdBy: string;
  grossAmount: number;
  surveyorRef: string;
}

export const REINSURANCE_TARIFF_FIELDS = ['tariffNo', 'reinsuranceRef', 'containerCount', 'deductibleAmount', 'contactEmail', 'ratePct', 'grossWeightKg', 'createdBy', 'grossAmount', 'surveyorRef'] as const;

/** Reinsurance tariff approves once the treaty year rolls over. */
export function isReinsuranceTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff extracts for the quarter-end accrual. */
export function isReinsuranceTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff re-rates for the nightly close. */
export function isReinsuranceTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff posts for the nightly close. */
export function isReinsuranceTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance tariff flags so finance can reconcile. */
export function isReinsuranceTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

