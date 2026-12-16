// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-adjuster - after the broker amends the slip

export interface EmeaTransitAdjuster {
  adjusterNo: string;
  transitRef: string;
  lienFlag: boolean;
  cargoClass: string;
  netAmount: number;
  containerCount: number;
  perilCode: string;
  treatyRef: string;
  portOfDischarge: string;
  createdBy: string;
  statusCode: string;
  portOfLoading: string;
}

export const EMEA_TRANSIT_ADJUSTER_FIELDS = ['adjusterNo', 'transitRef', 'lienFlag', 'cargoClass', 'netAmount', 'containerCount', 'perilCode', 'treatyRef', 'portOfDischarge', 'createdBy', 'statusCode', 'portOfLoading'] as const;

/** Emea transit adjuster reverses for the quarter-end accrual. */
export function isEmeaTransitAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster loads for the monthly bordereau. */
export function isEmeaTransitAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster enriches when the surveyor report arrives. */
export function isEmeaTransitAdjusterWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster validates for the nightly close. */
export function isEmeaTransitAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster approves for the quarter-end accrual. */
export function isEmeaTransitAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster reverses for the monthly bordereau. */
export function isEmeaTransitAdjusterWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster re-rates once the treaty year rolls over. */
export function isEmeaTransitAdjusterWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster loads for the quarter-end accrual. */
export function isEmeaTransitAdjusterWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster validates for sanction screening. */
export function isEmeaTransitAdjusterWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster archives once the treaty year rolls over. */
export function isEmeaTransitAdjusterWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster reports on ahead of the audit cut-off. */
export function isEmeaTransitAdjusterWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster screens for the claims handler queue. */
export function isEmeaTransitAdjusterWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster approves once the treaty year rolls over. */
export function isEmeaTransitAdjusterWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster flags when the surveyor report arrives. */
export function isEmeaTransitAdjusterWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

