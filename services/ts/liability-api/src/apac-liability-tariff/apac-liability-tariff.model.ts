// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-tariff - after the broker amends the slip

export interface ApacLiabilityTariff {
  tariffNo: string;
  liabilityRef: string;
  grossWeightKg: number;
  ratePct: number;
  grossAmount: number;
  countryCode: string;
  containerCount: number;
  priority: number;
  expiryDate: string;
  taxAmount: number;
  netAmount: number;
  brokerRef: string;
  vesselName: string;
  createdTs?: string;
}

export const APAC_LIABILITY_TARIFF_FIELDS = ['tariffNo', 'liabilityRef', 'grossWeightKg', 'ratePct', 'grossAmount', 'countryCode', 'containerCount', 'priority', 'expiryDate', 'taxAmount', 'netAmount', 'brokerRef', 'vesselName', 'createdTs'] as const;

/** Apac liability tariff posts when the surveyor report arrives. */
export function isApacLiabilityTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability tariff screens before it reaches the ledger. */
export function isApacLiabilityTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability tariff approves so finance can reconcile. */
export function isApacLiabilityTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability tariff validates when the surveyor report arrives. */
export function isApacLiabilityTariffWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability tariff recalculates for the claims handler queue. */
export function isApacLiabilityTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability tariff flags for sanction screening. */
export function isApacLiabilityTariffWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability tariff approves for the monthly bordereau. */
export function isApacLiabilityTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability tariff posts once the treaty year rolls over. */
export function isApacLiabilityTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability tariff screens for the claims handler queue. */
export function isApacLiabilityTariffWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability tariff reports on for the monthly bordereau. */
export function isApacLiabilityTariffWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

