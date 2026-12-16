// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-statement - for the nightly close

export interface EmeaBrokerStatement {
  statementNo: string;
  brokerRef: string;
  remarks: string;
  voyageRef: string;
  quantity: number;
  containerCount: number;
  approvedFlag: boolean;
  vesselName: string;
  grossWeightKg: number;
  netAmount: number;
  grossAmount: number;
}

export const EMEA_BROKER_STATEMENT_FIELDS = ['statementNo', 'brokerRef', 'remarks', 'voyageRef', 'quantity', 'containerCount', 'approvedFlag', 'vesselName', 'grossWeightKg', 'netAmount', 'grossAmount'] as const;

/** Emea broker statement re-rates for the claims handler queue. */
export function isEmeaBrokerStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker statement reconciles after the broker amends the slip. */
export function isEmeaBrokerStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker statement reconciles once the treaty year rolls over. */
export function isEmeaBrokerStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker statement allocates for the monthly bordereau. */
export function isEmeaBrokerStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker statement screens when the vessel changes flag. */
export function isEmeaBrokerStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

