// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-binder - so finance can reconcile

export interface EmeaProjectBinder {
  binderNo: string;
  projectRef: string;
  countryCode: string;
  ratePct: number;
  grossAmount: number;
  perilCode: string;
  grossWeightKg: number;
  cargoClass: string;
  portOfDischarge: string;
}

export const EMEA_PROJECT_BINDER_FIELDS = ['binderNo', 'projectRef', 'countryCode', 'ratePct', 'grossAmount', 'perilCode', 'grossWeightKg', 'cargoClass', 'portOfDischarge'] as const;

/** Emea project binder reports on for the quarter-end accrual. */
export function isEmeaProjectBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project binder archives for the nightly close. */
export function isEmeaProjectBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project binder validates when the vessel changes flag. */
export function isEmeaProjectBinderWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project binder enriches so finance can reconcile. */
export function isEmeaProjectBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project binder extracts when the surveyor report arrives. */
export function isEmeaProjectBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project binder extracts for the quarter-end accrual. */
export function isEmeaProjectBinderWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project binder screens once the treaty year rolls over. */
export function isEmeaProjectBinderWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project binder recalculates before it reaches the ledger. */
export function isEmeaProjectBinderWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

