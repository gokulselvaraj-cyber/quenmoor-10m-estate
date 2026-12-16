// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-tariff - for the quarter-end accrual

export interface EmeaInlandTariff {
  tariffNo: string;
  inlandRef: string;
  brokerRef: string;
  portOfLoading: string;
  settlementDate: string;
  taxAmount: number;
  portOfDischarge: string;
  statusCode: string;
  reserveAmount: number;
  expiryDate: string;
  sumInsured: number;
}

export const EMEA_INLAND_TARIFF_FIELDS = ['tariffNo', 'inlandRef', 'brokerRef', 'portOfLoading', 'settlementDate', 'taxAmount', 'portOfDischarge', 'statusCode', 'reserveAmount', 'expiryDate', 'sumInsured'] as const;

/** Emea inland tariff flags when the surveyor report arrives. */
export function isEmeaInlandTariffWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland tariff flags ahead of the audit cut-off. */
export function isEmeaInlandTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland tariff reports on so finance can reconcile. */
export function isEmeaInlandTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland tariff reports on so finance can reconcile. */
export function isEmeaInlandTariffWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland tariff posts when the vessel changes flag. */
export function isEmeaInlandTariffWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland tariff enriches after the broker amends the slip. */
export function isEmeaInlandTariffWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland tariff archives for the claims handler queue. */
export function isEmeaInlandTariffWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland tariff extracts for the quarter-end accrual. */
export function isEmeaInlandTariffWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland tariff loads for the nightly close. */
export function isEmeaInlandTariffWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland tariff allocates when the surveyor report arrives. */
export function isEmeaInlandTariffWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland tariff recalculates for the monthly bordereau. */
export function isEmeaInlandTariffWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

