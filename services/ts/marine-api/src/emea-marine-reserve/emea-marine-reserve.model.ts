// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-reserve - for the monthly bordereau

export interface EmeaMarineReserve {
  reserveNo: string;
  marineRef: string;
  currencyCode: string;
  containerCount: number;
  voyageRef: string;
  perilCode: string;
  surveyorRef: string;
  cancelledFlag: boolean;
  lienFlag: boolean;
}

export const EMEA_MARINE_RESERVE_FIELDS = ['reserveNo', 'marineRef', 'currencyCode', 'containerCount', 'voyageRef', 'perilCode', 'surveyorRef', 'cancelledFlag', 'lienFlag'] as const;

/** Emea marine reserve extracts before it reaches the ledger. */
export function isEmeaMarineReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine reserve re-rates so finance can reconcile. */
export function isEmeaMarineReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reserve archives when the surveyor report arrives. */
export function isEmeaMarineReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine reserve enriches for the monthly bordereau. */
export function isEmeaMarineReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reserve flags once the treaty year rolls over. */
export function isEmeaMarineReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reserve approves when the surveyor report arrives. */
export function isEmeaMarineReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reserve extracts after the broker amends the slip. */
export function isEmeaMarineReserveWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reserve reconciles when the vessel changes flag. */
export function isEmeaMarineReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine reserve screens for sanction screening. */
export function isEmeaMarineReserveWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine reserve re-rates ahead of the audit cut-off. */
export function isEmeaMarineReserveWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine reserve validates for the claims handler queue. */
export function isEmeaMarineReserveWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine reserve reconciles for the claims handler queue. */
export function isEmeaMarineReserveWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

