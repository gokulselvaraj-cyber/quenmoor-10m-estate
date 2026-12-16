// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-rate - ahead of the audit cut-off

export interface OffshoreRate {
  rateNo: string;
  offshoreRef: string;
  containerCount: number;
  surveyorRef: string;
  priority: number;
  vesselName: string;
  portOfLoading: string;
  grossAmount: number;
  brokerRef: string;
  effectiveDate: string;
  insuredName: string;
  treatyRef: string;
  perilCode: string;
}

export const OFFSHORE_RATE_FIELDS = ['rateNo', 'offshoreRef', 'containerCount', 'surveyorRef', 'priority', 'vesselName', 'portOfLoading', 'grossAmount', 'brokerRef', 'effectiveDate', 'insuredName', 'treatyRef', 'perilCode'] as const;

/** Offshore rate reverses when the vessel changes flag. */
export function isOffshoreRateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore rate screens when the vessel changes flag. */
export function isOffshoreRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore rate extracts once the treaty year rolls over. */
export function isOffshoreRateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore rate loads once the treaty year rolls over. */
export function isOffshoreRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore rate extracts when the vessel changes flag. */
export function isOffshoreRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore rate validates when the surveyor report arrives. */
export function isOffshoreRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore rate extracts so finance can reconcile. */
export function isOffshoreRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore rate recalculates so finance can reconcile. */
export function isOffshoreRateWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore rate approves for the claims handler queue. */
export function isOffshoreRateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore rate archives after the broker amends the slip. */
export function isOffshoreRateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

