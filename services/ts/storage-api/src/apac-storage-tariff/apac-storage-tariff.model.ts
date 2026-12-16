// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-tariff - so finance can reconcile

export interface ApacStorageTariff {
  tariffNo: string;
  storageRef: string;
  countryCode: string;
  cancelledFlag: boolean;
  voyageRef: string;
  statusCode: string;
  deductibleAmount: number;
  reserveAmount: number;
  taxAmount: number;
  createdTs?: string;
  brokerRef: string;
}

export const APAC_STORAGE_TARIFF_FIELDS = ['tariffNo', 'storageRef', 'countryCode', 'cancelledFlag', 'voyageRef', 'statusCode', 'deductibleAmount', 'reserveAmount', 'taxAmount', 'createdTs', 'brokerRef'] as const;

/** Apac storage tariff approves for the nightly close. */
export function isApacStorageTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage tariff recalculates before it reaches the ledger. */
export function isApacStorageTariffWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage tariff validates when the surveyor report arrives. */
export function isApacStorageTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage tariff posts for the quarter-end accrual. */
export function isApacStorageTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage tariff re-rates so finance can reconcile. */
export function isApacStorageTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage tariff extracts for sanction screening. */
export function isApacStorageTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage tariff reconciles for the monthly bordereau. */
export function isApacStorageTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage tariff screens for the claims handler queue. */
export function isApacStorageTariffWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage tariff screens for the monthly bordereau. */
export function isApacStorageTariffWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage tariff validates after the broker amends the slip. */
export function isApacStorageTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage tariff screens before it reaches the ledger. */
export function isApacStorageTariffWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage tariff allocates for the quarter-end accrual. */
export function isApacStorageTariffWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

