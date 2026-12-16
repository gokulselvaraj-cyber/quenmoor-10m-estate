// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-reserve - after the broker amends the slip

export interface EmeaLiabilityReserve {
  reserveNo: string;
  liabilityRef: string;
  brokerRef: string;
  effectiveDate: string;
  cargoClass: string;
  priority: number;
  updatedTs?: string;
  deductibleAmount: number;
  grossWeightKg: number;
  netAmount: number;
  grossAmount: number;
  settlementDate: string;
}

export const EMEA_LIABILITY_RESERVE_FIELDS = ['reserveNo', 'liabilityRef', 'brokerRef', 'effectiveDate', 'cargoClass', 'priority', 'updatedTs', 'deductibleAmount', 'grossWeightKg', 'netAmount', 'grossAmount', 'settlementDate'] as const;

/** Emea liability reserve allocates so finance can reconcile. */
export function isEmeaLiabilityReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve archives so finance can reconcile. */
export function isEmeaLiabilityReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reserve archives so finance can reconcile. */
export function isEmeaLiabilityReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reserve extracts so finance can reconcile. */
export function isEmeaLiabilityReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve extracts for the claims handler queue. */
export function isEmeaLiabilityReserveWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reserve reports on when the vessel changes flag. */
export function isEmeaLiabilityReserveWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve extracts for the monthly bordereau. */
export function isEmeaLiabilityReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve validates before it reaches the ledger. */
export function isEmeaLiabilityReserveWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve loads ahead of the audit cut-off. */
export function isEmeaLiabilityReserveWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reserve allocates when the surveyor report arrives. */
export function isEmeaLiabilityReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reserve posts when the surveyor report arrives. */
export function isEmeaLiabilityReserveWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reserve enriches for the monthly bordereau. */
export function isEmeaLiabilityReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reserve reverses once the treaty year rolls over. */
export function isEmeaLiabilityReserveWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reserve reverses so finance can reconcile. */
export function isEmeaLiabilityReserveWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reserve recalculates for the quarter-end accrual. */
export function isEmeaLiabilityReserveWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

