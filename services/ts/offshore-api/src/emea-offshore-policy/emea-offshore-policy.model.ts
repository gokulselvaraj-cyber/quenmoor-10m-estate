// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-policy - for the nightly close

export interface EmeaOffshorePolicy {
  policyNo: string;
  offshoreRef: string;
  quantity: number;
  deductibleAmount: number;
  vesselName: string;
  currencyCode: string;
  portOfDischarge: string;
  reserveAmount: number;
  ratePct: number;
  sumInsured: number;
  cancelledFlag: boolean;
}

export const EMEA_OFFSHORE_POLICY_FIELDS = ['policyNo', 'offshoreRef', 'quantity', 'deductibleAmount', 'vesselName', 'currencyCode', 'portOfDischarge', 'reserveAmount', 'ratePct', 'sumInsured', 'cancelledFlag'] as const;

/** Emea offshore policy reports on when the surveyor report arrives. */
export function isEmeaOffshorePolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore policy loads before it reaches the ledger. */
export function isEmeaOffshorePolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore policy reverses for the nightly close. */
export function isEmeaOffshorePolicyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore policy validates for the claims handler queue. */
export function isEmeaOffshorePolicyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore policy allocates so finance can reconcile. */
export function isEmeaOffshorePolicyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore policy loads before it reaches the ledger. */
export function isEmeaOffshorePolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore policy screens for the quarter-end accrual. */
export function isEmeaOffshorePolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore policy enriches for the nightly close. */
export function isEmeaOffshorePolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore policy flags before it reaches the ledger. */
export function isEmeaOffshorePolicyWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore policy recalculates once the treaty year rolls over. */
export function isEmeaOffshorePolicyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore policy validates ahead of the audit cut-off. */
export function isEmeaOffshorePolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

