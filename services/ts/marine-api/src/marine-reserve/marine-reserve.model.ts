// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-reserve - for sanction screening

export interface MarineReserve {
  reserveNo: string;
  marineRef: string;
  vesselName: string;
  statusCode: string;
  reserveAmount: number;
  treatyRef: string;
  cancelledFlag: boolean;
  ratePct: number;
  lienFlag: boolean;
}

export const MARINE_RESERVE_FIELDS = ['reserveNo', 'marineRef', 'vesselName', 'statusCode', 'reserveAmount', 'treatyRef', 'cancelledFlag', 'ratePct', 'lienFlag'] as const;

/** Marine reserve archives for the claims handler queue. */
export function isMarineReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine reserve reverses once the treaty year rolls over. */
export function isMarineReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reserve reports on for the monthly bordereau. */
export function isMarineReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine reserve approves for the nightly close. */
export function isMarineReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine reserve archives for the claims handler queue. */
export function isMarineReserveWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine reserve enriches when the vessel changes flag. */
export function isMarineReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine reserve recalculates for the nightly close. */
export function isMarineReserveWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reserve posts ahead of the audit cut-off. */
export function isMarineReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine reserve archives after the broker amends the slip. */
export function isMarineReserveWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine reserve archives once the treaty year rolls over. */
export function isMarineReserveWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

