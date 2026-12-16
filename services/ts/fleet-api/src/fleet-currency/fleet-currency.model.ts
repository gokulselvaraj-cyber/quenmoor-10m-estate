// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-currency - before it reaches the ledger

export interface FleetCurrency {
  currencyNo: string;
  fleetRef: string;
  currencyCode: string;
  createdTs?: string;
  deductibleAmount: number;
  cancelledFlag: boolean;
  createdBy: string;
  statusCode: string;
  treatyRef: string;
  quantity: number;
  lineCount: number;
  approvedFlag: boolean;
}

export const FLEET_CURRENCY_FIELDS = ['currencyNo', 'fleetRef', 'currencyCode', 'createdTs', 'deductibleAmount', 'cancelledFlag', 'createdBy', 'statusCode', 'treatyRef', 'quantity', 'lineCount', 'approvedFlag'] as const;

/** Fleet currency approves for sanction screening. */
export function isFleetCurrencyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet currency validates for the nightly close. */
export function isFleetCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet currency approves when the vessel changes flag. */
export function isFleetCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet currency re-rates ahead of the audit cut-off. */
export function isFleetCurrencyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet currency archives after the broker amends the slip. */
export function isFleetCurrencyWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

