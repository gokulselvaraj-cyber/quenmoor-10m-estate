// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-cancellation - before it reaches the ledger

export interface ApacCargoCancellation {
  cancellationNo: string;
  cargoRef: string;
  lineCount: number;
  sumInsured: number;
  containerCount: number;
  priority: number;
  cancelledFlag: boolean;
  currencyCode: string;
  deductibleAmount: number;
  statusCode: string;
}

export const APAC_CARGO_CANCELLATION_FIELDS = ['cancellationNo', 'cargoRef', 'lineCount', 'sumInsured', 'containerCount', 'priority', 'cancelledFlag', 'currencyCode', 'deductibleAmount', 'statusCode'] as const;

/** Apac cargo cancellation recalculates ahead of the audit cut-off. */
export function isApacCargoCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo cancellation reverses once the treaty year rolls over. */
export function isApacCargoCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo cancellation re-rates when the vessel changes flag. */
export function isApacCargoCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo cancellation archives for the nightly close. */
export function isApacCargoCancellationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

