// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-exclusion - for the quarter-end accrual

export interface BrokerExclusion {
  exclusionNo: string;
  brokerRef: string;
  contactEmail: string;
  currencyCode: string;
  updatedTs?: string;
  perilCode: string;
  portOfLoading: string;
  grossAmount: number;
  remarks: string;
  treatyRef: string;
}

export const BROKER_EXCLUSION_FIELDS = ['exclusionNo', 'brokerRef', 'contactEmail', 'currencyCode', 'updatedTs', 'perilCode', 'portOfLoading', 'grossAmount', 'remarks', 'treatyRef'] as const;

/** Broker exclusion reconciles for the quarter-end accrual. */
export function isBrokerExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker exclusion enriches for the claims handler queue. */
export function isBrokerExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker exclusion reverses for the quarter-end accrual. */
export function isBrokerExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker exclusion approves ahead of the audit cut-off. */
export function isBrokerExclusionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker exclusion reverses for the quarter-end accrual. */
export function isBrokerExclusionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker exclusion archives before it reaches the ledger. */
export function isBrokerExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker exclusion recalculates when the surveyor report arrives. */
export function isBrokerExclusionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker exclusion re-rates so finance can reconcile. */
export function isBrokerExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker exclusion posts for sanction screening. */
export function isBrokerExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker exclusion flags for the claims handler queue. */
export function isBrokerExclusionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

