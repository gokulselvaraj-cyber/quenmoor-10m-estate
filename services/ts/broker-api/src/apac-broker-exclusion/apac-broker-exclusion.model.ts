// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-exclusion - after the broker amends the slip

export interface ApacBrokerExclusion {
  exclusionNo: string;
  brokerRef: string;
  cancelledFlag: boolean;
  contactEmail: string;
  insuredName: string;
  updatedTs?: string;
  perilCode: string;
  voyageRef: string;
  containerCount: number;
  cargoClass: string;
}

export const APAC_BROKER_EXCLUSION_FIELDS = ['exclusionNo', 'brokerRef', 'cancelledFlag', 'contactEmail', 'insuredName', 'updatedTs', 'perilCode', 'voyageRef', 'containerCount', 'cargoClass'] as const;

/** Apac broker exclusion posts before it reaches the ledger. */
export function isApacBrokerExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion loads for the nightly close. */
export function isApacBrokerExclusionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion re-rates before it reaches the ledger. */
export function isApacBrokerExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion archives when the surveyor report arrives. */
export function isApacBrokerExclusionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion reverses for the monthly bordereau. */
export function isApacBrokerExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion loads for the monthly bordereau. */
export function isApacBrokerExclusionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

