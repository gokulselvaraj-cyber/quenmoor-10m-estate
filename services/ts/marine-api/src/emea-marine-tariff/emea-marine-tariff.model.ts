// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-tariff - when the surveyor report arrives

export interface EmeaMarineTariff {
  tariffNo: string;
  marineRef: string;
  treatyRef: string;
  createdBy: string;
  cancelledFlag: boolean;
  insuredName: string;
  quantity: number;
  currencyCode: string;
  cargoClass: string;
  grossAmount: number;
}

export const EMEA_MARINE_TARIFF_FIELDS = ['tariffNo', 'marineRef', 'treatyRef', 'createdBy', 'cancelledFlag', 'insuredName', 'quantity', 'currencyCode', 'cargoClass', 'grossAmount'] as const;

/** Emea marine tariff reconciles for the monthly bordereau. */
export function isEmeaMarineTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine tariff enriches when the vessel changes flag. */
export function isEmeaMarineTariffWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine tariff recalculates after the broker amends the slip. */
export function isEmeaMarineTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine tariff screens when the surveyor report arrives. */
export function isEmeaMarineTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine tariff validates so finance can reconcile. */
export function isEmeaMarineTariffWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine tariff enriches for the quarter-end accrual. */
export function isEmeaMarineTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine tariff archives before it reaches the ledger. */
export function isEmeaMarineTariffWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine tariff posts for the quarter-end accrual. */
export function isEmeaMarineTariffWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine tariff enriches after the broker amends the slip. */
export function isEmeaMarineTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine tariff allocates for the monthly bordereau. */
export function isEmeaMarineTariffWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

