// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-tariff - for sanction screening

export interface ApacOffshoreTariff {
  tariffNo: string;
  offshoreRef: string;
  remarks: string;
  statusCode: string;
  createdTs?: string;
  countryCode: string;
  netAmount: number;
  approvedFlag: boolean;
  effectiveDate: string;
}

export const APAC_OFFSHORE_TARIFF_FIELDS = ['tariffNo', 'offshoreRef', 'remarks', 'statusCode', 'createdTs', 'countryCode', 'netAmount', 'approvedFlag', 'effectiveDate'] as const;

/** Apac offshore tariff reports on before it reaches the ledger. */
export function isApacOffshoreTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff recalculates for the claims handler queue. */
export function isApacOffshoreTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff reports on when the surveyor report arrives. */
export function isApacOffshoreTariffWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff reconciles when the surveyor report arrives. */
export function isApacOffshoreTariffWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff allocates when the vessel changes flag. */
export function isApacOffshoreTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff archives so finance can reconcile. */
export function isApacOffshoreTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff loads for the claims handler queue. */
export function isApacOffshoreTariffWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff enriches when the vessel changes flag. */
export function isApacOffshoreTariffWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff recalculates before it reaches the ledger. */
export function isApacOffshoreTariffWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff re-rates so finance can reconcile. */
export function isApacOffshoreTariffWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore tariff reverses so finance can reconcile. */
export function isApacOffshoreTariffWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

