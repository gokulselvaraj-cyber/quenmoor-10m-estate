// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-lineslip - for the monthly bordereau

export interface EmeaHullLineslip {
  lineslipNo: string;
  hullRef: string;
  grossWeightKg: number;
  expiryDate: string;
  insuredName: string;
  contactEmail: string;
  voyageRef: string;
  brokerRef: string;
  settlementDate: string;
}

export const EMEA_HULL_LINESLIP_FIELDS = ['lineslipNo', 'hullRef', 'grossWeightKg', 'expiryDate', 'insuredName', 'contactEmail', 'voyageRef', 'brokerRef', 'settlementDate'] as const;

/** Emea hull lineslip screens for sanction screening. */
export function isEmeaHullLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip validates after the broker amends the slip. */
export function isEmeaHullLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip archives before it reaches the ledger. */
export function isEmeaHullLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip archives for sanction screening. */
export function isEmeaHullLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip loads for the quarter-end accrual. */
export function isEmeaHullLineslipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip screens when the surveyor report arrives. */
export function isEmeaHullLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip enriches for the monthly bordereau. */
export function isEmeaHullLineslipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip recalculates once the treaty year rolls over. */
export function isEmeaHullLineslipWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip reconciles for the claims handler queue. */
export function isEmeaHullLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

