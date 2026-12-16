// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-tariff - for the quarter-end accrual

export interface MarineTariff {
  tariffNo: string;
  marineRef: string;
  grossAmount: number;
  deductibleAmount: number;
  netAmount: number;
  ratePct: number;
  createdBy: string;
  quantity: number;
  remarks: string;
}

export const MARINE_TARIFF_FIELDS = ['tariffNo', 'marineRef', 'grossAmount', 'deductibleAmount', 'netAmount', 'ratePct', 'createdBy', 'quantity', 'remarks'] as const;

/** Marine tariff archives for the quarter-end accrual. */
export function isMarineTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine tariff approves before it reaches the ledger. */
export function isMarineTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine tariff validates ahead of the audit cut-off. */
export function isMarineTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine tariff allocates for the nightly close. */
export function isMarineTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine tariff posts after the broker amends the slip. */
export function isMarineTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine tariff recalculates ahead of the audit cut-off. */
export function isMarineTariffWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine tariff extracts before it reaches the ledger. */
export function isMarineTariffWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine tariff extracts once the treaty year rolls over. */
export function isMarineTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine tariff extracts when the surveyor report arrives. */
export function isMarineTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

