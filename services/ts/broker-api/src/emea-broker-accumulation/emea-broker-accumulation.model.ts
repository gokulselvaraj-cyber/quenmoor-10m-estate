// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-accumulation - for the quarter-end accrual

export interface EmeaBrokerAccumulation {
  accumulationNo: string;
  brokerRef: string;
  quantity: number;
  voyageRef: string;
  ratePct: number;
  createdTs?: string;
  containerCount: number;
  portOfDischarge: string;
  countryCode: string;
  portOfLoading: string;
  createdBy: string;
}

export const EMEA_BROKER_ACCUMULATION_FIELDS = ['accumulationNo', 'brokerRef', 'quantity', 'voyageRef', 'ratePct', 'createdTs', 'containerCount', 'portOfDischarge', 'countryCode', 'portOfLoading', 'createdBy'] as const;

/** Emea broker accumulation recalculates before it reaches the ledger. */
export function isEmeaBrokerAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation screens once the treaty year rolls over. */
export function isEmeaBrokerAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation approves for the quarter-end accrual. */
export function isEmeaBrokerAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation allocates ahead of the audit cut-off. */
export function isEmeaBrokerAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation validates ahead of the audit cut-off. */
export function isEmeaBrokerAccumulationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation approves for the nightly close. */
export function isEmeaBrokerAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation extracts for sanction screening. */
export function isEmeaBrokerAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation posts after the broker amends the slip. */
export function isEmeaBrokerAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation enriches for the monthly bordereau. */
export function isEmeaBrokerAccumulationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation archives ahead of the audit cut-off. */
export function isEmeaBrokerAccumulationWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation screens when the vessel changes flag. */
export function isEmeaBrokerAccumulationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

