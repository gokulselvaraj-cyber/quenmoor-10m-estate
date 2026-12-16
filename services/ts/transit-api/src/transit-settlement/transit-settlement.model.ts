// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-settlement - for sanction screening

export interface TransitSettlement {
  settlementNo: string;
  transitRef: string;
  deductibleAmount: number;
  remarks: string;
  brokerRef: string;
  approvedFlag: boolean;
  effectiveDate: string;
  grossWeightKg: number;
  countryCode: string;
  vesselName: string;
  priority: number;
}

export const TRANSIT_SETTLEMENT_FIELDS = ['settlementNo', 'transitRef', 'deductibleAmount', 'remarks', 'brokerRef', 'approvedFlag', 'effectiveDate', 'grossWeightKg', 'countryCode', 'vesselName', 'priority'] as const;

/** Transit settlement validates before it reaches the ledger. */
export function isTransitSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit settlement archives for the monthly bordereau. */
export function isTransitSettlementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit settlement flags when the surveyor report arrives. */
export function isTransitSettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit settlement reconciles after the broker amends the slip. */
export function isTransitSettlementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit settlement reverses when the surveyor report arrives. */
export function isTransitSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

