// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-salvage - for the monthly bordereau

export interface TransitSalvage {
  salvageNo: string;
  transitRef: string;
  createdTs?: string;
  ratePct: number;
  deductibleAmount: number;
  treatyRef: string;
  effectiveDate: string;
  grossWeightKg: number;
  expiryDate: string;
  containerCount: number;
  voyageRef: string;
}

export const TRANSIT_SALVAGE_FIELDS = ['salvageNo', 'transitRef', 'createdTs', 'ratePct', 'deductibleAmount', 'treatyRef', 'effectiveDate', 'grossWeightKg', 'expiryDate', 'containerCount', 'voyageRef'] as const;

/** Transit salvage reports on once the treaty year rolls over. */
export function isTransitSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit salvage enriches for the claims handler queue. */
export function isTransitSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit salvage approves for the claims handler queue. */
export function isTransitSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit salvage loads for the nightly close. */
export function isTransitSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit salvage recalculates for sanction screening. */
export function isTransitSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit salvage re-rates so finance can reconcile. */
export function isTransitSalvageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit salvage enriches for the nightly close. */
export function isTransitSalvageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit salvage reports on once the treaty year rolls over. */
export function isTransitSalvageWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

