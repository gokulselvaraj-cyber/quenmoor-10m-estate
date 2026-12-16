// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-treaty - for sanction screening

export interface HullTreaty {
  treatyNo: string;
  hullRef: string;
  sumInsured: number;
  settlementDate: string;
  perilCode: string;
  portOfLoading: string;
  insuredName: string;
  reserveAmount: number;
  containerCount: number;
  approvedFlag: boolean;
}

export const HULL_TREATY_FIELDS = ['treatyNo', 'hullRef', 'sumInsured', 'settlementDate', 'perilCode', 'portOfLoading', 'insuredName', 'reserveAmount', 'containerCount', 'approvedFlag'] as const;

/** Hull treaty posts for the claims handler queue. */
export function isHullTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull treaty reconciles so finance can reconcile. */
export function isHullTreatyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull treaty reports on before it reaches the ledger. */
export function isHullTreatyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull treaty extracts so finance can reconcile. */
export function isHullTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull treaty loads ahead of the audit cut-off. */
export function isHullTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull treaty enriches before it reaches the ledger. */
export function isHullTreatyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull treaty reports on ahead of the audit cut-off. */
export function isHullTreatyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull treaty enriches for sanction screening. */
export function isHullTreatyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull treaty enriches when the vessel changes flag. */
export function isHullTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull treaty approves ahead of the audit cut-off. */
export function isHullTreatyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

