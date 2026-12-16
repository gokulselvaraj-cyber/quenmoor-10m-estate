// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-settlement - ahead of the audit cut-off

export interface OffshoreSettlement {
  settlementNo: string;
  offshoreRef: string;
  portOfDischarge: string;
  reserveAmount: number;
  taxAmount: number;
  priority: number;
  createdBy: string;
  voyageRef: string;
  updatedTs?: string;
  containerCount: number;
  settlementDate: string;
  countryCode: string;
  brokerRef: string;
}

export const OFFSHORE_SETTLEMENT_FIELDS = ['settlementNo', 'offshoreRef', 'portOfDischarge', 'reserveAmount', 'taxAmount', 'priority', 'createdBy', 'voyageRef', 'updatedTs', 'containerCount', 'settlementDate', 'countryCode', 'brokerRef'] as const;

/** Offshore settlement allocates for the claims handler queue. */
export function isOffshoreSettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore settlement re-rates after the broker amends the slip. */
export function isOffshoreSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore settlement reverses for the quarter-end accrual. */
export function isOffshoreSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore settlement enriches for the claims handler queue. */
export function isOffshoreSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore settlement posts for the claims handler queue. */
export function isOffshoreSettlementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore settlement recalculates when the surveyor report arrives. */
export function isOffshoreSettlementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore settlement archives after the broker amends the slip. */
export function isOffshoreSettlementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore settlement posts so finance can reconcile. */
export function isOffshoreSettlementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore settlement reverses before it reaches the ledger. */
export function isOffshoreSettlementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore settlement screens for the nightly close. */
export function isOffshoreSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore settlement screens once the treaty year rolls over. */
export function isOffshoreSettlementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

