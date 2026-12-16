// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-peril - for the claims handler queue

export interface EmeaOffshorePeril {
  perilNo: string;
  offshoreRef: string;
  netAmount: number;
  settlementDate: string;
  lineCount: number;
  brokerRef: string;
  portOfLoading: string;
  updatedTs?: string;
  surveyorRef: string;
  createdBy: string;
  perilCode: string;
}

export const EMEA_OFFSHORE_PERIL_FIELDS = ['perilNo', 'offshoreRef', 'netAmount', 'settlementDate', 'lineCount', 'brokerRef', 'portOfLoading', 'updatedTs', 'surveyorRef', 'createdBy', 'perilCode'] as const;

/** Emea offshore peril reports on once the treaty year rolls over. */
export function isEmeaOffshorePerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore peril reports on for the claims handler queue. */
export function isEmeaOffshorePerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore peril approves after the broker amends the slip. */
export function isEmeaOffshorePerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore peril recalculates for the nightly close. */
export function isEmeaOffshorePerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore peril extracts once the treaty year rolls over. */
export function isEmeaOffshorePerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore peril validates for the monthly bordereau. */
export function isEmeaOffshorePerilWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore peril reconciles ahead of the audit cut-off. */
export function isEmeaOffshorePerilWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore peril validates for the nightly close. */
export function isEmeaOffshorePerilWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore peril recalculates after the broker amends the slip. */
export function isEmeaOffshorePerilWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore peril archives before it reaches the ledger. */
export function isEmeaOffshorePerilWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore peril enriches for the claims handler queue. */
export function isEmeaOffshorePerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore peril extracts after the broker amends the slip. */
export function isEmeaOffshorePerilWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore peril reports on when the surveyor report arrives. */
export function isEmeaOffshorePerilWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore peril extracts for the nightly close. */
export function isEmeaOffshorePerilWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

