// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-insured - for sanction screening

export interface EmeaLiabilityInsured {
  insuredNo: string;
  liabilityRef: string;
  lineCount: number;
  currencyCode: string;
  portOfDischarge: string;
  insuredName: string;
  updatedTs?: string;
  containerCount: number;
  voyageRef: string;
  expiryDate: string;
  approvedFlag: boolean;
  cancelledFlag: boolean;
}

export const EMEA_LIABILITY_INSURED_FIELDS = ['insuredNo', 'liabilityRef', 'lineCount', 'currencyCode', 'portOfDischarge', 'insuredName', 'updatedTs', 'containerCount', 'voyageRef', 'expiryDate', 'approvedFlag', 'cancelledFlag'] as const;

/** Emea liability insured loads for the monthly bordereau. */
export function isEmeaLiabilityInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability insured archives for sanction screening. */
export function isEmeaLiabilityInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability insured flags once the treaty year rolls over. */
export function isEmeaLiabilityInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability insured archives for sanction screening. */
export function isEmeaLiabilityInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability insured loads for sanction screening. */
export function isEmeaLiabilityInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability insured re-rates for the nightly close. */
export function isEmeaLiabilityInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability insured reverses for the monthly bordereau. */
export function isEmeaLiabilityInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability insured archives after the broker amends the slip. */
export function isEmeaLiabilityInsuredWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability insured approves when the vessel changes flag. */
export function isEmeaLiabilityInsuredWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability insured posts for sanction screening. */
export function isEmeaLiabilityInsuredWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability insured extracts so finance can reconcile. */
export function isEmeaLiabilityInsuredWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability insured enriches for sanction screening. */
export function isEmeaLiabilityInsuredWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability insured reports on for sanction screening. */
export function isEmeaLiabilityInsuredWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

