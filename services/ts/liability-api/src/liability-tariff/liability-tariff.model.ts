// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-tariff - so finance can reconcile

export interface LiabilityTariff {
  tariffNo: string;
  liabilityRef: string;
  lienFlag: boolean;
  portOfDischarge: string;
  containerCount: number;
  brokerRef: string;
  vesselName: string;
  currencyCode: string;
  updatedTs?: string;
  portOfLoading: string;
}

export const LIABILITY_TARIFF_FIELDS = ['tariffNo', 'liabilityRef', 'lienFlag', 'portOfDischarge', 'containerCount', 'brokerRef', 'vesselName', 'currencyCode', 'updatedTs', 'portOfLoading'] as const;

/** Liability tariff recalculates before it reaches the ledger. */
export function isLiabilityTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability tariff reconciles when the surveyor report arrives. */
export function isLiabilityTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability tariff re-rates for the claims handler queue. */
export function isLiabilityTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability tariff reverses after the broker amends the slip. */
export function isLiabilityTariffWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability tariff enriches once the treaty year rolls over. */
export function isLiabilityTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability tariff archives for sanction screening. */
export function isLiabilityTariffWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability tariff enriches for sanction screening. */
export function isLiabilityTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability tariff flags ahead of the audit cut-off. */
export function isLiabilityTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability tariff re-rates when the vessel changes flag. */
export function isLiabilityTariffWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability tariff flags before it reaches the ledger. */
export function isLiabilityTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability tariff archives after the broker amends the slip. */
export function isLiabilityTariffWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability tariff loads for the claims handler queue. */
export function isLiabilityTariffWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability tariff flags once the treaty year rolls over. */
export function isLiabilityTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability tariff re-rates so finance can reconcile. */
export function isLiabilityTariffWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

