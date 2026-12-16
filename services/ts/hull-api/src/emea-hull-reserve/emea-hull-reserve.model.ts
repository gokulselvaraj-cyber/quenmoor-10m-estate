// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-reserve - for the nightly close

export interface EmeaHullReserve {
  reserveNo: string;
  hullRef: string;
  grossAmount: number;
  vesselName: string;
  cancelledFlag: boolean;
  voyageRef: string;
  portOfLoading: string;
  cargoClass: string;
  portOfDischarge: string;
  netAmount: number;
}

export const EMEA_HULL_RESERVE_FIELDS = ['reserveNo', 'hullRef', 'grossAmount', 'vesselName', 'cancelledFlag', 'voyageRef', 'portOfLoading', 'cargoClass', 'portOfDischarge', 'netAmount'] as const;

/** Emea hull reserve loads when the surveyor report arrives. */
export function isEmeaHullReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull reserve enriches for the monthly bordereau. */
export function isEmeaHullReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull reserve recalculates before it reaches the ledger. */
export function isEmeaHullReserveWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reserve posts for the claims handler queue. */
export function isEmeaHullReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

