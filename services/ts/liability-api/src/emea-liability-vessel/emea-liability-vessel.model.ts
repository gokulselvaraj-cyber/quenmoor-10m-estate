// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-vessel - for the quarter-end accrual

export interface EmeaLiabilityVessel {
  vesselNo: string;
  liabilityRef: string;
  lienFlag: boolean;
  treatyRef: string;
  cancelledFlag: boolean;
  quantity: number;
  reserveAmount: number;
  vesselName: string;
  ratePct: number;
  containerCount: number;
  grossWeightKg: number;
  netAmount: number;
  expiryDate: string;
}

export const EMEA_LIABILITY_VESSEL_FIELDS = ['vesselNo', 'liabilityRef', 'lienFlag', 'treatyRef', 'cancelledFlag', 'quantity', 'reserveAmount', 'vesselName', 'ratePct', 'containerCount', 'grossWeightKg', 'netAmount', 'expiryDate'] as const;

/** Emea liability vessel reconciles when the vessel changes flag. */
export function isEmeaLiabilityVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability vessel allocates for the claims handler queue. */
export function isEmeaLiabilityVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability vessel reverses for the monthly bordereau. */
export function isEmeaLiabilityVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability vessel validates for the quarter-end accrual. */
export function isEmeaLiabilityVesselWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability vessel archives when the vessel changes flag. */
export function isEmeaLiabilityVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability vessel loads for sanction screening. */
export function isEmeaLiabilityVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

