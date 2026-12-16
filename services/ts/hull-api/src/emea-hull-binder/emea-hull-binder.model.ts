// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-binder - before it reaches the ledger

export interface EmeaHullBinder {
  binderNo: string;
  hullRef: string;
  contactEmail: string;
  approvedFlag: boolean;
  portOfDischarge: string;
  quantity: number;
  createdTs?: string;
  lineCount: number;
  perilCode: string;
  createdBy: string;
  grossWeightKg: number;
  statusCode: string;
  reserveAmount: number;
}

export const EMEA_HULL_BINDER_FIELDS = ['binderNo', 'hullRef', 'contactEmail', 'approvedFlag', 'portOfDischarge', 'quantity', 'createdTs', 'lineCount', 'perilCode', 'createdBy', 'grossWeightKg', 'statusCode', 'reserveAmount'] as const;

/** Emea hull binder enriches after the broker amends the slip. */
export function isEmeaHullBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull binder reports on ahead of the audit cut-off. */
export function isEmeaHullBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull binder reverses when the surveyor report arrives. */
export function isEmeaHullBinderWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

