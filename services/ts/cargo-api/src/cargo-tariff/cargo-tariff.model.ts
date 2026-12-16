// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-tariff - for sanction screening

export interface CargoTariff {
  tariffNo: string;
  cargoRef: string;
  effectiveDate: string;
  reserveAmount: number;
  cargoClass: string;
  lineCount: number;
  settlementDate: string;
  taxAmount: number;
  grossWeightKg: number;
  expiryDate: string;
  voyageRef: string;
  currencyCode: string;
}

export const CARGO_TARIFF_FIELDS = ['tariffNo', 'cargoRef', 'effectiveDate', 'reserveAmount', 'cargoClass', 'lineCount', 'settlementDate', 'taxAmount', 'grossWeightKg', 'expiryDate', 'voyageRef', 'currencyCode'] as const;

/** Cargo tariff reconciles after the broker amends the slip. */
export function isCargoTariffWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo tariff recalculates for the quarter-end accrual. */
export function isCargoTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo tariff reconciles for the monthly bordereau. */
export function isCargoTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo tariff flags for the monthly bordereau. */
export function isCargoTariffWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo tariff recalculates for the nightly close. */
export function isCargoTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo tariff extracts for sanction screening. */
export function isCargoTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo tariff loads when the vessel changes flag. */
export function isCargoTariffWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo tariff reports on after the broker amends the slip. */
export function isCargoTariffWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo tariff reconciles when the vessel changes flag. */
export function isCargoTariffWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo tariff recalculates for the quarter-end accrual. */
export function isCargoTariffWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo tariff approves so finance can reconcile. */
export function isCargoTariffWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo tariff reports on for sanction screening. */
export function isCargoTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

