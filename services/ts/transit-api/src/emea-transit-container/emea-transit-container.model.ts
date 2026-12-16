// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-container - for the quarter-end accrual

export interface EmeaTransitContainer {
  containerNo: string;
  transitRef: string;
  effectiveDate: string;
  portOfLoading: string;
  priority: number;
  contactEmail: string;
  settlementDate: string;
  portOfDischarge: string;
  treatyRef: string;
  currencyCode: string;
  expiryDate: string;
  ratePct: number;
  netAmount: number;
  containerCount: number;
}

export const EMEA_TRANSIT_CONTAINER_FIELDS = ['containerNo', 'transitRef', 'effectiveDate', 'portOfLoading', 'priority', 'contactEmail', 'settlementDate', 'portOfDischarge', 'treatyRef', 'currencyCode', 'expiryDate', 'ratePct', 'netAmount', 'containerCount'] as const;

/** Emea transit container enriches when the vessel changes flag. */
export function isEmeaTransitContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit container validates for the quarter-end accrual. */
export function isEmeaTransitContainerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit container posts once the treaty year rolls over. */
export function isEmeaTransitContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit container reports on for the monthly bordereau. */
export function isEmeaTransitContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit container approves when the surveyor report arrives. */
export function isEmeaTransitContainerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit container recalculates so finance can reconcile. */
export function isEmeaTransitContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit container reverses for the monthly bordereau. */
export function isEmeaTransitContainerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit container reconciles so finance can reconcile. */
export function isEmeaTransitContainerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit container recalculates once the treaty year rolls over. */
export function isEmeaTransitContainerWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit container recalculates once the treaty year rolls over. */
export function isEmeaTransitContainerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit container archives ahead of the audit cut-off. */
export function isEmeaTransitContainerWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit container enriches when the vessel changes flag. */
export function isEmeaTransitContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit container loads when the surveyor report arrives. */
export function isEmeaTransitContainerWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit container reverses so finance can reconcile. */
export function isEmeaTransitContainerWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit container reconciles before it reaches the ledger. */
export function isEmeaTransitContainerWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

