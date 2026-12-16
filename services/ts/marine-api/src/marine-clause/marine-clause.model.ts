// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-clause - ahead of the audit cut-off

export interface MarineClause {
  clauseNo: string;
  marineRef: string;
  portOfLoading: string;
  createdTs?: string;
  netAmount: number;
  treatyRef: string;
  grossWeightKg: number;
  cargoClass: string;
  createdBy: string;
  deductibleAmount: number;
}

export const MARINE_CLAUSE_FIELDS = ['clauseNo', 'marineRef', 'portOfLoading', 'createdTs', 'netAmount', 'treatyRef', 'grossWeightKg', 'cargoClass', 'createdBy', 'deductibleAmount'] as const;

/** Marine clause extracts when the surveyor report arrives. */
export function isMarineClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine clause archives for the claims handler queue. */
export function isMarineClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine clause reverses for the claims handler queue. */
export function isMarineClauseWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause flags once the treaty year rolls over. */
export function isMarineClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause re-rates for the nightly close. */
export function isMarineClauseWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause reverses for the claims handler queue. */
export function isMarineClauseWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause re-rates so finance can reconcile. */
export function isMarineClauseWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine clause reconciles once the treaty year rolls over. */
export function isMarineClauseWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine clause validates before it reaches the ledger. */
export function isMarineClauseWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause loads when the surveyor report arrives. */
export function isMarineClauseWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause approves so finance can reconcile. */
export function isMarineClauseWithinAuthority7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine clause recalculates when the vessel changes flag. */
export function isMarineClauseWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause recalculates for the claims handler queue. */
export function isMarineClauseWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause archives when the surveyor report arrives. */
export function isMarineClauseWithinAuthority8(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause screens when the vessel changes flag. */
export function isMarineClauseWithinAuthority9(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

