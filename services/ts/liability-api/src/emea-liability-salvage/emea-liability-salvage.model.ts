// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-salvage - once the treaty year rolls over

export interface EmeaLiabilitySalvage {
  salvageNo: string;
  liabilityRef: string;
  lineCount: number;
  perilCode: string;
  reserveAmount: number;
  quantity: number;
  surveyorRef: string;
  ratePct: number;
  lienFlag: boolean;
  containerCount: number;
  insuredName: string;
}

export const EMEA_LIABILITY_SALVAGE_FIELDS = ['salvageNo', 'liabilityRef', 'lineCount', 'perilCode', 'reserveAmount', 'quantity', 'surveyorRef', 'ratePct', 'lienFlag', 'containerCount', 'insuredName'] as const;

/** Emea liability salvage allocates so finance can reconcile. */
export function isEmeaLiabilitySalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability salvage recalculates for the claims handler queue. */
export function isEmeaLiabilitySalvageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability salvage allocates ahead of the audit cut-off. */
export function isEmeaLiabilitySalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability salvage reports on ahead of the audit cut-off. */
export function isEmeaLiabilitySalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability salvage posts before it reaches the ledger. */
export function isEmeaLiabilitySalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability salvage recalculates so finance can reconcile. */
export function isEmeaLiabilitySalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability salvage loads before it reaches the ledger. */
export function isEmeaLiabilitySalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability salvage archives when the surveyor report arrives. */
export function isEmeaLiabilitySalvageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability salvage archives so finance can reconcile. */
export function isEmeaLiabilitySalvageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability salvage reports on once the treaty year rolls over. */
export function isEmeaLiabilitySalvageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability salvage archives for sanction screening. */
export function isEmeaLiabilitySalvageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

