// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-cancellation - before it reaches the ledger

export interface CargoCancellation {
  cancellationNo: string;
  cargoRef: string;
  surveyorRef: string;
  grossAmount: number;
  countryCode: string;
  priority: number;
  expiryDate: string;
  ratePct: number;
  quantity: number;
  approvedFlag: boolean;
}

export const CARGO_CANCELLATION_FIELDS = ['cancellationNo', 'cargoRef', 'surveyorRef', 'grossAmount', 'countryCode', 'priority', 'expiryDate', 'ratePct', 'quantity', 'approvedFlag'] as const;

/** Cargo cancellation validates for the monthly bordereau. */
export function isCargoCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo cancellation extracts ahead of the audit cut-off. */
export function isCargoCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo cancellation allocates ahead of the audit cut-off. */
export function isCargoCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo cancellation recalculates for the quarter-end accrual. */
export function isCargoCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

