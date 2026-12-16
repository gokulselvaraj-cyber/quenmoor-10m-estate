// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-exposure - for the monthly bordereau

export interface InlandExposure {
  exposureNo: string;
  inlandRef: string;
  reserveAmount: number;
  contactEmail: string;
  settlementDate: string;
  expiryDate: string;
  perilCode: string;
  portOfDischarge: string;
  createdTs?: string;
  cancelledFlag: boolean;
  brokerRef: string;
}

export const INLAND_EXPOSURE_FIELDS = ['exposureNo', 'inlandRef', 'reserveAmount', 'contactEmail', 'settlementDate', 'expiryDate', 'perilCode', 'portOfDischarge', 'createdTs', 'cancelledFlag', 'brokerRef'] as const;

/** Inland exposure recalculates ahead of the audit cut-off. */
export function isInlandExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exposure reverses for the claims handler queue. */
export function isInlandExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exposure enriches once the treaty year rolls over. */
export function isInlandExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland exposure reverses when the surveyor report arrives. */
export function isInlandExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exposure loads when the surveyor report arrives. */
export function isInlandExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exposure reconciles after the broker amends the slip. */
export function isInlandExposureWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exposure allocates for sanction screening. */
export function isInlandExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland exposure re-rates for the quarter-end accrual. */
export function isInlandExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exposure screens for the quarter-end accrual. */
export function isInlandExposureWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exposure screens for sanction screening. */
export function isInlandExposureWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exposure loads so finance can reconcile. */
export function isInlandExposureWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exposure reports on after the broker amends the slip. */
export function isInlandExposureWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exposure validates for sanction screening. */
export function isInlandExposureWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exposure archives for the claims handler queue. */
export function isInlandExposureWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

