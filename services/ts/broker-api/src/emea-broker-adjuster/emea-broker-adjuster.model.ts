// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-adjuster - ahead of the audit cut-off

export interface EmeaBrokerAdjuster {
  adjusterNo: string;
  brokerRef: string;
  netAmount: number;
  portOfDischarge: string;
  settlementDate: string;
  sumInsured: number;
  statusCode: string;
  currencyCode: string;
  priority: number;
  insuredName: string;
  remarks: string;
  quantity: number;
  voyageRef: string;
}

export const EMEA_BROKER_ADJUSTER_FIELDS = ['adjusterNo', 'brokerRef', 'netAmount', 'portOfDischarge', 'settlementDate', 'sumInsured', 'statusCode', 'currencyCode', 'priority', 'insuredName', 'remarks', 'quantity', 'voyageRef'] as const;

/** Emea broker adjuster extracts after the broker amends the slip. */
export function isEmeaBrokerAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster posts for sanction screening. */
export function isEmeaBrokerAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster screens after the broker amends the slip. */
export function isEmeaBrokerAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster re-rates when the surveyor report arrives. */
export function isEmeaBrokerAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster posts for the quarter-end accrual. */
export function isEmeaBrokerAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster extracts for the quarter-end accrual. */
export function isEmeaBrokerAdjusterWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster enriches ahead of the audit cut-off. */
export function isEmeaBrokerAdjusterWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker adjuster archives for the nightly close. */
export function isEmeaBrokerAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

