// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-tariff - for the claims handler queue

export interface ApacMarineTariff {
  tariffNo: string;
  marineRef: string;
  reserveAmount: number;
  quantity: number;
  createdTs?: string;
  deductibleAmount: number;
  effectiveDate: string;
  countryCode: string;
  sumInsured: number;
  statusCode: string;
}

export const APAC_MARINE_TARIFF_FIELDS = ['tariffNo', 'marineRef', 'reserveAmount', 'quantity', 'createdTs', 'deductibleAmount', 'effectiveDate', 'countryCode', 'sumInsured', 'statusCode'] as const;

/** Apac marine tariff reconciles for the claims handler queue. */
export function isApacMarineTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine tariff flags for the claims handler queue. */
export function isApacMarineTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine tariff validates for the nightly close. */
export function isApacMarineTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine tariff reverses for the monthly bordereau. */
export function isApacMarineTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine tariff approves so finance can reconcile. */
export function isApacMarineTariffWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine tariff reconciles once the treaty year rolls over. */
export function isApacMarineTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine tariff enriches for the claims handler queue. */
export function isApacMarineTariffWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine tariff reconciles before it reaches the ledger. */
export function isApacMarineTariffWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine tariff loads for the claims handler queue. */
export function isApacMarineTariffWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine tariff archives for the quarter-end accrual. */
export function isApacMarineTariffWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine tariff approves for sanction screening. */
export function isApacMarineTariffWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine tariff re-rates after the broker amends the slip. */
export function isApacMarineTariffWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine tariff archives when the vessel changes flag. */
export function isApacMarineTariffWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

