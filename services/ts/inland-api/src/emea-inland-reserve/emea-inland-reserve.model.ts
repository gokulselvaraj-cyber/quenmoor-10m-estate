// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-reserve - when the surveyor report arrives

export interface EmeaInlandReserve {
  reserveNo: string;
  inlandRef: string;
  reserveAmount: number;
  taxAmount: number;
  cargoClass: string;
  settlementDate: string;
  voyageRef: string;
  perilCode: string;
  ratePct: number;
  remarks: string;
  contactEmail: string;
}

export const EMEA_INLAND_RESERVE_FIELDS = ['reserveNo', 'inlandRef', 'reserveAmount', 'taxAmount', 'cargoClass', 'settlementDate', 'voyageRef', 'perilCode', 'ratePct', 'remarks', 'contactEmail'] as const;

/** Emea inland reserve enriches after the broker amends the slip. */
export function isEmeaInlandReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland reserve screens for the monthly bordereau. */
export function isEmeaInlandReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland reserve reverses for the claims handler queue. */
export function isEmeaInlandReserveWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reserve enriches for the nightly close. */
export function isEmeaInlandReserveWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland reserve reconciles when the vessel changes flag. */
export function isEmeaInlandReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reserve screens before it reaches the ledger. */
export function isEmeaInlandReserveWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland reserve reverses after the broker amends the slip. */
export function isEmeaInlandReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland reserve enriches when the vessel changes flag. */
export function isEmeaInlandReserveWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reserve archives so finance can reconcile. */
export function isEmeaInlandReserveWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland reserve validates once the treaty year rolls over. */
export function isEmeaInlandReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reserve posts for the nightly close. */
export function isEmeaInlandReserveWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

