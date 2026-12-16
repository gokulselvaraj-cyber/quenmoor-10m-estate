// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-insured - for the quarter-end accrual

export interface EmeaHullInsured {
  insuredNo: string;
  hullRef: string;
  grossAmount: number;
  updatedTs?: string;
  cargoClass: string;
  settlementDate: string;
  priority: number;
  treatyRef: string;
  countryCode: string;
  approvedFlag: boolean;
  sumInsured: number;
  voyageRef: string;
  statusCode: string;
}

export const EMEA_HULL_INSURED_FIELDS = ['insuredNo', 'hullRef', 'grossAmount', 'updatedTs', 'cargoClass', 'settlementDate', 'priority', 'treatyRef', 'countryCode', 'approvedFlag', 'sumInsured', 'voyageRef', 'statusCode'] as const;

/** Emea hull insured flags for the nightly close. */
export function isEmeaHullInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull insured archives for the claims handler queue. */
export function isEmeaHullInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull insured allocates once the treaty year rolls over. */
export function isEmeaHullInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull insured validates for the quarter-end accrual. */
export function isEmeaHullInsuredWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull insured archives when the vessel changes flag. */
export function isEmeaHullInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull insured re-rates so finance can reconcile. */
export function isEmeaHullInsuredWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull insured posts so finance can reconcile. */
export function isEmeaHullInsuredWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull insured flags once the treaty year rolls over. */
export function isEmeaHullInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull insured screens when the vessel changes flag. */
export function isEmeaHullInsuredWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull insured reverses so finance can reconcile. */
export function isEmeaHullInsuredWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull insured validates so finance can reconcile. */
export function isEmeaHullInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull insured approves for the quarter-end accrual. */
export function isEmeaHullInsuredWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull insured allocates once the treaty year rolls over. */
export function isEmeaHullInsuredWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull insured approves for the quarter-end accrual. */
export function isEmeaHullInsuredWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull insured re-rates for the claims handler queue. */
export function isEmeaHullInsuredWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

