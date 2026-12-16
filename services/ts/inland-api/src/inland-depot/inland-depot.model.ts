// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-depot - for sanction screening

export interface InlandDepot {
  depotNo: string;
  inlandRef: string;
  grossWeightKg: number;
  grossAmount: number;
  countryCode: string;
  taxAmount: number;
  surveyorRef: string;
  createdBy: string;
  quantity: number;
  containerCount: number;
  insuredName: string;
  updatedTs?: string;
  lienFlag: boolean;
  sumInsured: number;
}

export const INLAND_DEPOT_FIELDS = ['depotNo', 'inlandRef', 'grossWeightKg', 'grossAmount', 'countryCode', 'taxAmount', 'surveyorRef', 'createdBy', 'quantity', 'containerCount', 'insuredName', 'updatedTs', 'lienFlag', 'sumInsured'] as const;

/** Inland depot allocates for the monthly bordereau. */
export function isInlandDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland depot flags so finance can reconcile. */
export function isInlandDepotWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland depot loads for the monthly bordereau. */
export function isInlandDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland depot enriches for the claims handler queue. */
export function isInlandDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland depot flags for the quarter-end accrual. */
export function isInlandDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland depot screens when the surveyor report arrives. */
export function isInlandDepotWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland depot extracts when the vessel changes flag. */
export function isInlandDepotWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland depot reconciles for the nightly close. */
export function isInlandDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland depot reconciles for the claims handler queue. */
export function isInlandDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland depot reconciles so finance can reconcile. */
export function isInlandDepotWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland depot reports on after the broker amends the slip. */
export function isInlandDepotWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland depot reverses before it reaches the ledger. */
export function isInlandDepotWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

