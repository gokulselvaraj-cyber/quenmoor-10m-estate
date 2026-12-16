// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-depot - so finance can reconcile

export interface EmeaLiabilityDepot {
  depotNo: string;
  liabilityRef: string;
  brokerRef: string;
  surveyorRef: string;
  portOfDischarge: string;
  createdTs?: string;
  priority: number;
  containerCount: number;
  grossAmount: number;
  grossWeightKg: number;
  voyageRef: string;
  sumInsured: number;
  settlementDate: string;
}

export const EMEA_LIABILITY_DEPOT_FIELDS = ['depotNo', 'liabilityRef', 'brokerRef', 'surveyorRef', 'portOfDischarge', 'createdTs', 'priority', 'containerCount', 'grossAmount', 'grossWeightKg', 'voyageRef', 'sumInsured', 'settlementDate'] as const;

/** Emea liability depot re-rates after the broker amends the slip. */
export function isEmeaLiabilityDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability depot validates for the quarter-end accrual. */
export function isEmeaLiabilityDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability depot re-rates for the claims handler queue. */
export function isEmeaLiabilityDepotWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability depot reports on once the treaty year rolls over. */
export function isEmeaLiabilityDepotWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability depot reconciles for the nightly close. */
export function isEmeaLiabilityDepotWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability depot extracts for the claims handler queue. */
export function isEmeaLiabilityDepotWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability depot recalculates after the broker amends the slip. */
export function isEmeaLiabilityDepotWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

