// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-bordereau - when the surveyor report arrives

export interface EmeaHullBordereau {
  bordereauNo: string;
  hullRef: string;
  cancelledFlag: boolean;
  expiryDate: string;
  sumInsured: number;
  vesselName: string;
  quantity: number;
  effectiveDate: string;
  brokerRef: string;
  netAmount: number;
  settlementDate: string;
  statusCode: string;
}

export const EMEA_HULL_BORDEREAU_FIELDS = ['bordereauNo', 'hullRef', 'cancelledFlag', 'expiryDate', 'sumInsured', 'vesselName', 'quantity', 'effectiveDate', 'brokerRef', 'netAmount', 'settlementDate', 'statusCode'] as const;

/** Emea hull bordereau archives for the quarter-end accrual. */
export function isEmeaHullBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau screens for the claims handler queue. */
export function isEmeaHullBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau approves when the surveyor report arrives. */
export function isEmeaHullBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau recalculates ahead of the audit cut-off. */
export function isEmeaHullBordereauWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau archives when the surveyor report arrives. */
export function isEmeaHullBordereauWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau flags when the surveyor report arrives. */
export function isEmeaHullBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau reverses for the monthly bordereau. */
export function isEmeaHullBordereauWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau reverses so finance can reconcile. */
export function isEmeaHullBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau validates once the treaty year rolls over. */
export function isEmeaHullBordereauWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau archives after the broker amends the slip. */
export function isEmeaHullBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau archives for sanction screening. */
export function isEmeaHullBordereauWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau archives for the monthly bordereau. */
export function isEmeaHullBordereauWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau archives when the surveyor report arrives. */
export function isEmeaHullBordereauWithinAuthority7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau reports on for the quarter-end accrual. */
export function isEmeaHullBordereauWithinAuthority8(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

