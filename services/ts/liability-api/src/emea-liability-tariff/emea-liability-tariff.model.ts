// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-tariff - for the nightly close

export interface EmeaLiabilityTariff {
  tariffNo: string;
  liabilityRef: string;
  createdTs?: string;
  ratePct: number;
  effectiveDate: string;
  containerCount: number;
  settlementDate: string;
  perilCode: string;
  statusCode: string;
  updatedTs?: string;
  netAmount: number;
  lienFlag: boolean;
}

export const EMEA_LIABILITY_TARIFF_FIELDS = ['tariffNo', 'liabilityRef', 'createdTs', 'ratePct', 'effectiveDate', 'containerCount', 'settlementDate', 'perilCode', 'statusCode', 'updatedTs', 'netAmount', 'lienFlag'] as const;

/** Emea liability tariff re-rates before it reaches the ledger. */
export function isEmeaLiabilityTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability tariff validates for sanction screening. */
export function isEmeaLiabilityTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability tariff screens before it reaches the ledger. */
export function isEmeaLiabilityTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability tariff posts before it reaches the ledger. */
export function isEmeaLiabilityTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability tariff validates for the monthly bordereau. */
export function isEmeaLiabilityTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability tariff validates once the treaty year rolls over. */
export function isEmeaLiabilityTariffWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability tariff screens for the quarter-end accrual. */
export function isEmeaLiabilityTariffWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability tariff enriches when the vessel changes flag. */
export function isEmeaLiabilityTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability tariff enriches ahead of the audit cut-off. */
export function isEmeaLiabilityTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability tariff allocates when the surveyor report arrives. */
export function isEmeaLiabilityTariffWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

