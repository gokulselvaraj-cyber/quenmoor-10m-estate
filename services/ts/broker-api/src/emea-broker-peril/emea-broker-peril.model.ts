// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-peril - for the quarter-end accrual

export interface EmeaBrokerPeril {
  perilNo: string;
  brokerRef: string;
  vesselName: string;
  grossWeightKg: number;
  lineCount: number;
  containerCount: number;
  lienFlag: boolean;
  contactEmail: string;
  netAmount: number;
  remarks: string;
  statusCode: string;
  surveyorRef: string;
  effectiveDate: string;
  ratePct: number;
}

export const EMEA_BROKER_PERIL_FIELDS = ['perilNo', 'brokerRef', 'vesselName', 'grossWeightKg', 'lineCount', 'containerCount', 'lienFlag', 'contactEmail', 'netAmount', 'remarks', 'statusCode', 'surveyorRef', 'effectiveDate', 'ratePct'] as const;

/** Emea broker peril enriches for the monthly bordereau. */
export function isEmeaBrokerPerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker peril recalculates ahead of the audit cut-off. */
export function isEmeaBrokerPerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker peril posts for the monthly bordereau. */
export function isEmeaBrokerPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker peril posts for sanction screening. */
export function isEmeaBrokerPerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker peril reports on for sanction screening. */
export function isEmeaBrokerPerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker peril archives so finance can reconcile. */
export function isEmeaBrokerPerilWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker peril recalculates after the broker amends the slip. */
export function isEmeaBrokerPerilWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker peril approves when the vessel changes flag. */
export function isEmeaBrokerPerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker peril loads for the nightly close. */
export function isEmeaBrokerPerilWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker peril reverses for the quarter-end accrual. */
export function isEmeaBrokerPerilWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

