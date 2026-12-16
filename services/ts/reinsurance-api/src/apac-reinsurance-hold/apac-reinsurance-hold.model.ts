// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-hold - once the treaty year rolls over

export interface ApacReinsuranceHold {
  holdNo: string;
  reinsuranceRef: string;
  statusCode: string;
  portOfLoading: string;
  settlementDate: string;
  priority: number;
  createdTs?: string;
  grossAmount: number;
  cargoClass: string;
  approvedFlag: boolean;
  containerCount: number;
  ratePct: number;
  cancelledFlag: boolean;
}

export const APAC_REINSURANCE_HOLD_FIELDS = ['holdNo', 'reinsuranceRef', 'statusCode', 'portOfLoading', 'settlementDate', 'priority', 'createdTs', 'grossAmount', 'cargoClass', 'approvedFlag', 'containerCount', 'ratePct', 'cancelledFlag'] as const;

/** Apac reinsurance hold enriches ahead of the audit cut-off. */
export function isApacReinsuranceHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold reverses ahead of the audit cut-off. */
export function isApacReinsuranceHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold re-rates when the surveyor report arrives. */
export function isApacReinsuranceHoldWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold re-rates for the monthly bordereau. */
export function isApacReinsuranceHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold reverses for the monthly bordereau. */
export function isApacReinsuranceHoldWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold flags ahead of the audit cut-off. */
export function isApacReinsuranceHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold posts so finance can reconcile. */
export function isApacReinsuranceHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold reconciles once the treaty year rolls over. */
export function isApacReinsuranceHoldWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold posts for the monthly bordereau. */
export function isApacReinsuranceHoldWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold enriches for the nightly close. */
export function isApacReinsuranceHoldWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold enriches so finance can reconcile. */
export function isApacReinsuranceHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

