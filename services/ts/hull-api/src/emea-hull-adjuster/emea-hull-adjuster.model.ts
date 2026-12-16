// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-adjuster - when the surveyor report arrives

export interface EmeaHullAdjuster {
  adjusterNo: string;
  hullRef: string;
  portOfLoading: string;
  grossWeightKg: number;
  treatyRef: string;
  surveyorRef: string;
  settlementDate: string;
  containerCount: number;
  quantity: number;
  deductibleAmount: number;
  priority: number;
}

export const EMEA_HULL_ADJUSTER_FIELDS = ['adjusterNo', 'hullRef', 'portOfLoading', 'grossWeightKg', 'treatyRef', 'surveyorRef', 'settlementDate', 'containerCount', 'quantity', 'deductibleAmount', 'priority'] as const;

/** Emea hull adjuster approves ahead of the audit cut-off. */
export function isEmeaHullAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster flags once the treaty year rolls over. */
export function isEmeaHullAdjusterWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster validates for the claims handler queue. */
export function isEmeaHullAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster screens for sanction screening. */
export function isEmeaHullAdjusterWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

