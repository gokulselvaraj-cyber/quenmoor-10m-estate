// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-exposure - so finance can reconcile

export interface MarineExposure {
  exposureNo: string;
  marineRef: string;
  portOfLoading: string;
  treatyRef: string;
  surveyorRef: string;
  currencyCode: string;
  netAmount: number;
  createdTs?: string;
  settlementDate: string;
  quantity: number;
  lienFlag: boolean;
  cargoClass: string;
  containerCount: number;
}

export const MARINE_EXPOSURE_FIELDS = ['exposureNo', 'marineRef', 'portOfLoading', 'treatyRef', 'surveyorRef', 'currencyCode', 'netAmount', 'createdTs', 'settlementDate', 'quantity', 'lienFlag', 'cargoClass', 'containerCount'] as const;

/** Marine exposure re-rates for the claims handler queue. */
export function isMarineExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine exposure extracts when the vessel changes flag. */
export function isMarineExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine exposure reconciles ahead of the audit cut-off. */
export function isMarineExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine exposure posts for the claims handler queue. */
export function isMarineExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine exposure loads for the monthly bordereau. */
export function isMarineExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine exposure recalculates for the nightly close. */
export function isMarineExposureWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine exposure recalculates ahead of the audit cut-off. */
export function isMarineExposureWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine exposure re-rates for the quarter-end accrual. */
export function isMarineExposureWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine exposure validates ahead of the audit cut-off. */
export function isMarineExposureWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

