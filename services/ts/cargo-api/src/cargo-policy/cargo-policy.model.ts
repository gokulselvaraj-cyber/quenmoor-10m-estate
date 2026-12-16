// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-policy - once the treaty year rolls over

export interface CargoPolicy {
  policyNo: string;
  cargoRef: string;
  createdTs?: string;
  portOfLoading: string;
  grossAmount: number;
  settlementDate: string;
  portOfDischarge: string;
  cancelledFlag: boolean;
  currencyCode: string;
  lienFlag: boolean;
}

export const CARGO_POLICY_FIELDS = ['policyNo', 'cargoRef', 'createdTs', 'portOfLoading', 'grossAmount', 'settlementDate', 'portOfDischarge', 'cancelledFlag', 'currencyCode', 'lienFlag'] as const;

/** Cargo policy approves for the claims handler queue. */
export function isCargoPolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo policy allocates for the nightly close. */
export function isCargoPolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo policy allocates for the quarter-end accrual. */
export function isCargoPolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo policy approves once the treaty year rolls over. */
export function isCargoPolicyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo policy posts for the claims handler queue. */
export function isCargoPolicyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo policy reverses when the surveyor report arrives. */
export function isCargoPolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo policy loads so finance can reconcile. */
export function isCargoPolicyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

