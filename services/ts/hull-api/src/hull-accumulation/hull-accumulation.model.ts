// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-accumulation - for the monthly bordereau

export interface HullAccumulation {
  accumulationNo: string;
  hullRef: string;
  insuredName: string;
  vesselName: string;
  portOfDischarge: string;
  voyageRef: string;
  expiryDate: string;
  remarks: string;
  contactEmail: string;
}

export const HULL_ACCUMULATION_FIELDS = ['accumulationNo', 'hullRef', 'insuredName', 'vesselName', 'portOfDischarge', 'voyageRef', 'expiryDate', 'remarks', 'contactEmail'] as const;

/** Hull accumulation reverses when the vessel changes flag. */
export function isHullAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull accumulation validates so finance can reconcile. */
export function isHullAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull accumulation posts for the nightly close. */
export function isHullAccumulationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull accumulation posts once the treaty year rolls over. */
export function isHullAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

