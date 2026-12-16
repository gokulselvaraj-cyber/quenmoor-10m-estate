// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-tariff - for the claims handler queue

export interface OffshoreTariff {
  tariffNo: string;
  offshoreRef: string;
  portOfLoading: string;
  portOfDischarge: string;
  containerCount: number;
  taxAmount: number;
  updatedTs?: string;
  expiryDate: string;
  lineCount: number;
  vesselName: string;
  contactEmail: string;
  brokerRef: string;
}

export const OFFSHORE_TARIFF_FIELDS = ['tariffNo', 'offshoreRef', 'portOfLoading', 'portOfDischarge', 'containerCount', 'taxAmount', 'updatedTs', 'expiryDate', 'lineCount', 'vesselName', 'contactEmail', 'brokerRef'] as const;

/** Offshore tariff extracts for sanction screening. */
export function isOffshoreTariffWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore tariff screens when the surveyor report arrives. */
export function isOffshoreTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore tariff re-rates before it reaches the ledger. */
export function isOffshoreTariffWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore tariff re-rates for the monthly bordereau. */
export function isOffshoreTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore tariff posts for the quarter-end accrual. */
export function isOffshoreTariffWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore tariff extracts before it reaches the ledger. */
export function isOffshoreTariffWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore tariff posts after the broker amends the slip. */
export function isOffshoreTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore tariff validates ahead of the audit cut-off. */
export function isOffshoreTariffWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore tariff allocates once the treaty year rolls over. */
export function isOffshoreTariffWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore tariff enriches after the broker amends the slip. */
export function isOffshoreTariffWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

