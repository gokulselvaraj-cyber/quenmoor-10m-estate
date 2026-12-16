// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-accumulation - for the quarter-end accrual

export interface ApacOffshoreAccumulation {
  accumulationNo: string;
  offshoreRef: string;
  countryCode: string;
  cancelledFlag: boolean;
  remarks: string;
  containerCount: number;
  treatyRef: string;
  priority: number;
  grossAmount: number;
  approvedFlag: boolean;
}

export const APAC_OFFSHORE_ACCUMULATION_FIELDS = ['accumulationNo', 'offshoreRef', 'countryCode', 'cancelledFlag', 'remarks', 'containerCount', 'treatyRef', 'priority', 'grossAmount', 'approvedFlag'] as const;

/** Apac offshore accumulation loads for sanction screening. */
export function isApacOffshoreAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation reverses for the nightly close. */
export function isApacOffshoreAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation re-rates for the monthly bordereau. */
export function isApacOffshoreAccumulationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation screens for the claims handler queue. */
export function isApacOffshoreAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation recalculates for the monthly bordereau. */
export function isApacOffshoreAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation reports on for sanction screening. */
export function isApacOffshoreAccumulationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation reports on ahead of the audit cut-off. */
export function isApacOffshoreAccumulationWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation flags when the vessel changes flag. */
export function isApacOffshoreAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation re-rates when the surveyor report arrives. */
export function isApacOffshoreAccumulationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation flags for the claims handler queue. */
export function isApacOffshoreAccumulationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation reverses ahead of the audit cut-off. */
export function isApacOffshoreAccumulationWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation archives after the broker amends the slip. */
export function isApacOffshoreAccumulationWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation loads so finance can reconcile. */
export function isApacOffshoreAccumulationWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

