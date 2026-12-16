// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-settlement - for the nightly close

export interface ApacOffshoreSettlement {
  settlementNo: string;
  offshoreRef: string;
  surveyorRef: string;
  netAmount: number;
  portOfLoading: string;
  voyageRef: string;
  approvedFlag: boolean;
  treatyRef: string;
  vesselName: string;
  grossWeightKg: number;
}

export const APAC_OFFSHORE_SETTLEMENT_FIELDS = ['settlementNo', 'offshoreRef', 'surveyorRef', 'netAmount', 'portOfLoading', 'voyageRef', 'approvedFlag', 'treatyRef', 'vesselName', 'grossWeightKg'] as const;

/** Apac offshore settlement archives for the nightly close. */
export function isApacOffshoreSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore settlement allocates for sanction screening. */
export function isApacOffshoreSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore settlement allocates when the surveyor report arrives. */
export function isApacOffshoreSettlementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore settlement loads when the surveyor report arrives. */
export function isApacOffshoreSettlementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore settlement re-rates for the quarter-end accrual. */
export function isApacOffshoreSettlementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore settlement recalculates after the broker amends the slip. */
export function isApacOffshoreSettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore settlement reconciles for the quarter-end accrual. */
export function isApacOffshoreSettlementWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

