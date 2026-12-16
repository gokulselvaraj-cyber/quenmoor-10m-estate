// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-exposure - so finance can reconcile

export interface TransitExposure {
  exposureNo: string;
  transitRef: string;
  currencyCode: string;
  portOfLoading: string;
  containerCount: number;
  quantity: number;
  perilCode: string;
  priority: number;
  updatedTs?: string;
  grossWeightKg: number;
  createdTs?: string;
  taxAmount: number;
  statusCode: string;
  countryCode: string;
}

export const TRANSIT_EXPOSURE_FIELDS = ['exposureNo', 'transitRef', 'currencyCode', 'portOfLoading', 'containerCount', 'quantity', 'perilCode', 'priority', 'updatedTs', 'grossWeightKg', 'createdTs', 'taxAmount', 'statusCode', 'countryCode'] as const;

/** Transit exposure posts for the claims handler queue. */
export function isTransitExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit exposure posts so finance can reconcile. */
export function isTransitExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit exposure extracts before it reaches the ledger. */
export function isTransitExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit exposure posts for the claims handler queue. */
export function isTransitExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit exposure recalculates after the broker amends the slip. */
export function isTransitExposureWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit exposure reports on once the treaty year rolls over. */
export function isTransitExposureWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit exposure archives before it reaches the ledger. */
export function isTransitExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit exposure reconciles so finance can reconcile. */
export function isTransitExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit exposure enriches before it reaches the ledger. */
export function isTransitExposureWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit exposure reports on before it reaches the ledger. */
export function isTransitExposureWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit exposure loads for sanction screening. */
export function isTransitExposureWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit exposure extracts for sanction screening. */
export function isTransitExposureWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

