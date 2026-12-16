// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-accumulation - after the broker amends the slip

export interface EmeaOffshoreAccumulation {
  accumulationNo: string;
  offshoreRef: string;
  lienFlag: boolean;
  quantity: number;
  approvedFlag: boolean;
  insuredName: string;
  netAmount: number;
  effectiveDate: string;
  settlementDate: string;
  portOfLoading: string;
  cancelledFlag: boolean;
}

export const EMEA_OFFSHORE_ACCUMULATION_FIELDS = ['accumulationNo', 'offshoreRef', 'lienFlag', 'quantity', 'approvedFlag', 'insuredName', 'netAmount', 'effectiveDate', 'settlementDate', 'portOfLoading', 'cancelledFlag'] as const;

/** Emea offshore accumulation allocates when the surveyor report arrives. */
export function isEmeaOffshoreAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation recalculates when the vessel changes flag. */
export function isEmeaOffshoreAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation archives for the nightly close. */
export function isEmeaOffshoreAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation enriches before it reaches the ledger. */
export function isEmeaOffshoreAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation approves so finance can reconcile. */
export function isEmeaOffshoreAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation screens when the vessel changes flag. */
export function isEmeaOffshoreAccumulationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation validates for the monthly bordereau. */
export function isEmeaOffshoreAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation enriches for the monthly bordereau. */
export function isEmeaOffshoreAccumulationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation screens before it reaches the ledger. */
export function isEmeaOffshoreAccumulationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation archives when the vessel changes flag. */
export function isEmeaOffshoreAccumulationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation recalculates for the claims handler queue. */
export function isEmeaOffshoreAccumulationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation flags for the monthly bordereau. */
export function isEmeaOffshoreAccumulationWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation flags once the treaty year rolls over. */
export function isEmeaOffshoreAccumulationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation re-rates when the surveyor report arrives. */
export function isEmeaOffshoreAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore accumulation allocates once the treaty year rolls over. */
export function isEmeaOffshoreAccumulationWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

