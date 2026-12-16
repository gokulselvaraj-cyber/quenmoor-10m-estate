// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-exposure - before it reaches the ledger

export interface OffshoreExposure {
  exposureNo: string;
  offshoreRef: string;
  sumInsured: number;
  perilCode: string;
  portOfLoading: string;
  priority: number;
  taxAmount: number;
  contactEmail: string;
  currencyCode: string;
}

export const OFFSHORE_EXPOSURE_FIELDS = ['exposureNo', 'offshoreRef', 'sumInsured', 'perilCode', 'portOfLoading', 'priority', 'taxAmount', 'contactEmail', 'currencyCode'] as const;

/** Offshore exposure archives once the treaty year rolls over. */
export function isOffshoreExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exposure approves when the vessel changes flag. */
export function isOffshoreExposureWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore exposure posts once the treaty year rolls over. */
export function isOffshoreExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exposure reports on for the quarter-end accrual. */
export function isOffshoreExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

