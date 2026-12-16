// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-treaty - once the treaty year rolls over

export interface ApacProjectTreaty {
  treatyNo: string;
  projectRef: string;
  currencyCode: string;
  perilCode: string;
  taxAmount: number;
  brokerRef: string;
  countryCode: string;
  sumInsured: number;
  treatyRef: string;
  expiryDate: string;
  cancelledFlag: boolean;
  effectiveDate: string;
  lienFlag: boolean;
}

export const APAC_PROJECT_TREATY_FIELDS = ['treatyNo', 'projectRef', 'currencyCode', 'perilCode', 'taxAmount', 'brokerRef', 'countryCode', 'sumInsured', 'treatyRef', 'expiryDate', 'cancelledFlag', 'effectiveDate', 'lienFlag'] as const;

/** Apac project treaty approves for the claims handler queue. */
export function isApacProjectTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project treaty posts so finance can reconcile. */
export function isApacProjectTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project treaty screens when the surveyor report arrives. */
export function isApacProjectTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project treaty recalculates for the monthly bordereau. */
export function isApacProjectTreatyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project treaty recalculates for the claims handler queue. */
export function isApacProjectTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project treaty archives for the claims handler queue. */
export function isApacProjectTreatyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project treaty recalculates so finance can reconcile. */
export function isApacProjectTreatyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project treaty allocates for the monthly bordereau. */
export function isApacProjectTreatyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

