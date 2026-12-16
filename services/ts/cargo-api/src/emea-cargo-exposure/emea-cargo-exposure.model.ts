// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-exposure - for sanction screening

export interface EmeaCargoExposure {
  exposureNo: string;
  cargoRef: string;
  portOfLoading: string;
  updatedTs?: string;
  currencyCode: string;
  expiryDate: string;
  settlementDate: string;
  brokerRef: string;
  quantity: number;
  netAmount: number;
  statusCode: string;
}

export const EMEA_CARGO_EXPOSURE_FIELDS = ['exposureNo', 'cargoRef', 'portOfLoading', 'updatedTs', 'currencyCode', 'expiryDate', 'settlementDate', 'brokerRef', 'quantity', 'netAmount', 'statusCode'] as const;

/** Emea cargo exposure enriches before it reaches the ledger. */
export function isEmeaCargoExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure posts for sanction screening. */
export function isEmeaCargoExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure archives when the vessel changes flag. */
export function isEmeaCargoExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo exposure flags for the nightly close. */
export function isEmeaCargoExposureWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

