// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-tariff - for the quarter-end accrual

export interface EmeaStorageTariff {
  tariffNo: string;
  storageRef: string;
  voyageRef: string;
  cargoClass: string;
  approvedFlag: boolean;
  perilCode: string;
  grossWeightKg: number;
  lienFlag: boolean;
  portOfLoading: string;
}

export const EMEA_STORAGE_TARIFF_FIELDS = ['tariffNo', 'storageRef', 'voyageRef', 'cargoClass', 'approvedFlag', 'perilCode', 'grossWeightKg', 'lienFlag', 'portOfLoading'] as const;

/** Emea storage tariff screens so finance can reconcile. */
export function isEmeaStorageTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage tariff enriches for the quarter-end accrual. */
export function isEmeaStorageTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage tariff approves when the vessel changes flag. */
export function isEmeaStorageTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage tariff enriches so finance can reconcile. */
export function isEmeaStorageTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage tariff recalculates so finance can reconcile. */
export function isEmeaStorageTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage tariff approves for the claims handler queue. */
export function isEmeaStorageTariffWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage tariff loads once the treaty year rolls over. */
export function isEmeaStorageTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage tariff allocates when the surveyor report arrives. */
export function isEmeaStorageTariffWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage tariff posts once the treaty year rolls over. */
export function isEmeaStorageTariffWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage tariff flags when the surveyor report arrives. */
export function isEmeaStorageTariffWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage tariff allocates when the vessel changes flag. */
export function isEmeaStorageTariffWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage tariff flags after the broker amends the slip. */
export function isEmeaStorageTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage tariff reconciles for the claims handler queue. */
export function isEmeaStorageTariffWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage tariff reverses before it reaches the ledger. */
export function isEmeaStorageTariffWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage tariff screens ahead of the audit cut-off. */
export function isEmeaStorageTariffWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

