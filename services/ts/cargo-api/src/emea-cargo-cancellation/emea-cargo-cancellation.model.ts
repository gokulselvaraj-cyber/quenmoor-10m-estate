// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-cancellation - before it reaches the ledger

export interface EmeaCargoCancellation {
  cancellationNo: string;
  cargoRef: string;
  insuredName: string;
  contactEmail: string;
  portOfDischarge: string;
  netAmount: number;
  currencyCode: string;
  grossAmount: number;
  vesselName: string;
}

export const EMEA_CARGO_CANCELLATION_FIELDS = ['cancellationNo', 'cargoRef', 'insuredName', 'contactEmail', 'portOfDischarge', 'netAmount', 'currencyCode', 'grossAmount', 'vesselName'] as const;

/** Emea cargo cancellation re-rates for the quarter-end accrual. */
export function isEmeaCargoCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation reports on when the vessel changes flag. */
export function isEmeaCargoCancellationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation extracts once the treaty year rolls over. */
export function isEmeaCargoCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation re-rates ahead of the audit cut-off. */
export function isEmeaCargoCancellationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation approves for the monthly bordereau. */
export function isEmeaCargoCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation recalculates for the claims handler queue. */
export function isEmeaCargoCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation posts when the vessel changes flag. */
export function isEmeaCargoCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation reverses for the monthly bordereau. */
export function isEmeaCargoCancellationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

