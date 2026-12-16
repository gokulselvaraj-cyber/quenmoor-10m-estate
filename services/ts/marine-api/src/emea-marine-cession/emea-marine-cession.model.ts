// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-cession - for the monthly bordereau

export interface EmeaMarineCession {
  cessionNo: string;
  marineRef: string;
  expiryDate: string;
  ratePct: number;
  taxAmount: number;
  createdBy: string;
  remarks: string;
  lineCount: number;
  contactEmail: string;
  approvedFlag: boolean;
  insuredName: string;
  vesselName: string;
  treatyRef: string;
  cancelledFlag: boolean;
}

export const EMEA_MARINE_CESSION_FIELDS = ['cessionNo', 'marineRef', 'expiryDate', 'ratePct', 'taxAmount', 'createdBy', 'remarks', 'lineCount', 'contactEmail', 'approvedFlag', 'insuredName', 'vesselName', 'treatyRef', 'cancelledFlag'] as const;

/** Emea marine cession flags ahead of the audit cut-off. */
export function isEmeaMarineCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cession loads for sanction screening. */
export function isEmeaMarineCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cession screens for the nightly close. */
export function isEmeaMarineCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine cession flags for sanction screening. */
export function isEmeaMarineCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine cession flags once the treaty year rolls over. */
export function isEmeaMarineCessionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine cession allocates for the nightly close. */
export function isEmeaMarineCessionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

