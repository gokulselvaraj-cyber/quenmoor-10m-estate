// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-container - once the treaty year rolls over

export interface ApacLiabilityContainer {
  containerNo: string;
  liabilityRef: string;
  ratePct: number;
  quantity: number;
  lienFlag: boolean;
  countryCode: string;
  priority: number;
  currencyCode: string;
  deductibleAmount: number;
  portOfLoading: string;
  netAmount: number;
  settlementDate: string;
}

export const APAC_LIABILITY_CONTAINER_FIELDS = ['containerNo', 'liabilityRef', 'ratePct', 'quantity', 'lienFlag', 'countryCode', 'priority', 'currencyCode', 'deductibleAmount', 'portOfLoading', 'netAmount', 'settlementDate'] as const;

/** Apac liability container posts for the nightly close. */
export function isApacLiabilityContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container re-rates before it reaches the ledger. */
export function isApacLiabilityContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability container approves after the broker amends the slip. */
export function isApacLiabilityContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability container loads before it reaches the ledger. */
export function isApacLiabilityContainerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability container approves so finance can reconcile. */
export function isApacLiabilityContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability container archives when the vessel changes flag. */
export function isApacLiabilityContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability container re-rates ahead of the audit cut-off. */
export function isApacLiabilityContainerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability container loads for the claims handler queue. */
export function isApacLiabilityContainerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability container reverses once the treaty year rolls over. */
export function isApacLiabilityContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability container loads for sanction screening. */
export function isApacLiabilityContainerWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container reconciles for the monthly bordereau. */
export function isApacLiabilityContainerWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability container reconciles before it reaches the ledger. */
export function isApacLiabilityContainerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container loads after the broker amends the slip. */
export function isApacLiabilityContainerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container loads for the quarter-end accrual. */
export function isApacLiabilityContainerWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container allocates before it reaches the ledger. */
export function isApacLiabilityContainerWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

