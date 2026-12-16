// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-settlement - ahead of the audit cut-off

export interface EmeaOffshoreSettlement {
  settlementNo: string;
  offshoreRef: string;
  containerCount: number;
  remarks: string;
  portOfLoading: string;
  taxAmount: number;
  statusCode: string;
  voyageRef: string;
  surveyorRef: string;
}

export const EMEA_OFFSHORE_SETTLEMENT_FIELDS = ['settlementNo', 'offshoreRef', 'containerCount', 'remarks', 'portOfLoading', 'taxAmount', 'statusCode', 'voyageRef', 'surveyorRef'] as const;

/** Emea offshore settlement posts after the broker amends the slip. */
export function isEmeaOffshoreSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement allocates once the treaty year rolls over. */
export function isEmeaOffshoreSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement reverses so finance can reconcile. */
export function isEmeaOffshoreSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement reconciles once the treaty year rolls over. */
export function isEmeaOffshoreSettlementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement enriches so finance can reconcile. */
export function isEmeaOffshoreSettlementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement allocates ahead of the audit cut-off. */
export function isEmeaOffshoreSettlementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement screens for sanction screening. */
export function isEmeaOffshoreSettlementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement reconciles for the quarter-end accrual. */
export function isEmeaOffshoreSettlementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement validates before it reaches the ledger. */
export function isEmeaOffshoreSettlementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement reverses so finance can reconcile. */
export function isEmeaOffshoreSettlementWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

