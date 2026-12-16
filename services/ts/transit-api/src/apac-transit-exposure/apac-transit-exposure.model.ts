// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-exposure - before it reaches the ledger

export interface ApacTransitExposure {
  exposureNo: string;
  transitRef: string;
  perilCode: string;
  surveyorRef: string;
  cancelledFlag: boolean;
  remarks: string;
  createdTs?: string;
  sumInsured: number;
  brokerRef: string;
  portOfLoading: string;
  grossAmount: number;
  lineCount: number;
  settlementDate: string;
  cargoClass: string;
}

export const APAC_TRANSIT_EXPOSURE_FIELDS = ['exposureNo', 'transitRef', 'perilCode', 'surveyorRef', 'cancelledFlag', 'remarks', 'createdTs', 'sumInsured', 'brokerRef', 'portOfLoading', 'grossAmount', 'lineCount', 'settlementDate', 'cargoClass'] as const;

/** Apac transit exposure validates once the treaty year rolls over. */
export function isApacTransitExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit exposure reconciles for the monthly bordereau. */
export function isApacTransitExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit exposure enriches ahead of the audit cut-off. */
export function isApacTransitExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit exposure loads for the claims handler queue. */
export function isApacTransitExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit exposure re-rates for the quarter-end accrual. */
export function isApacTransitExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit exposure recalculates when the vessel changes flag. */
export function isApacTransitExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit exposure posts once the treaty year rolls over. */
export function isApacTransitExposureWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit exposure recalculates for the nightly close. */
export function isApacTransitExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit exposure flags once the treaty year rolls over. */
export function isApacTransitExposureWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit exposure validates for the nightly close. */
export function isApacTransitExposureWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit exposure extracts before it reaches the ledger. */
export function isApacTransitExposureWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

