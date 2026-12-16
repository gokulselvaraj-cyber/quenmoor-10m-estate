// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-warranty - for sanction screening

export interface ApacMarineWarranty {
  warrantyNo: string;
  marineRef: string;
  surveyorRef: string;
  ratePct: number;
  cargoClass: string;
  quantity: number;
  insuredName: string;
  taxAmount: number;
  deductibleAmount: number;
  approvedFlag: boolean;
  voyageRef: string;
  portOfLoading: string;
}

export const APAC_MARINE_WARRANTY_FIELDS = ['warrantyNo', 'marineRef', 'surveyorRef', 'ratePct', 'cargoClass', 'quantity', 'insuredName', 'taxAmount', 'deductibleAmount', 'approvedFlag', 'voyageRef', 'portOfLoading'] as const;

/** Apac marine warranty re-rates when the vessel changes flag. */
export function isApacMarineWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine warranty re-rates for the claims handler queue. */
export function isApacMarineWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine warranty recalculates so finance can reconcile. */
export function isApacMarineWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine warranty flags for the nightly close. */
export function isApacMarineWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine warranty reverses for the claims handler queue. */
export function isApacMarineWarrantyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine warranty extracts for the claims handler queue. */
export function isApacMarineWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine warranty enriches after the broker amends the slip. */
export function isApacMarineWarrantyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine warranty recalculates once the treaty year rolls over. */
export function isApacMarineWarrantyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine warranty extracts after the broker amends the slip. */
export function isApacMarineWarrantyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

