// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-premium - for the claims handler queue

export interface EmeaLiabilityPremium {
  premiumNo: string;
  liabilityRef: string;
  ratePct: number;
  createdBy: string;
  effectiveDate: string;
  approvedFlag: boolean;
  portOfDischarge: string;
  portOfLoading: string;
  currencyCode: string;
  settlementDate: string;
}

export const EMEA_LIABILITY_PREMIUM_FIELDS = ['premiumNo', 'liabilityRef', 'ratePct', 'createdBy', 'effectiveDate', 'approvedFlag', 'portOfDischarge', 'portOfLoading', 'currencyCode', 'settlementDate'] as const;

/** Emea liability premium extracts ahead of the audit cut-off. */
export function isEmeaLiabilityPremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability premium flags once the treaty year rolls over. */
export function isEmeaLiabilityPremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability premium reconciles when the vessel changes flag. */
export function isEmeaLiabilityPremiumWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability premium allocates for the claims handler queue. */
export function isEmeaLiabilityPremiumWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability premium posts for the claims handler queue. */
export function isEmeaLiabilityPremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability premium enriches for the nightly close. */
export function isEmeaLiabilityPremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability premium posts for the nightly close. */
export function isEmeaLiabilityPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability premium reverses for the claims handler queue. */
export function isEmeaLiabilityPremiumWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability premium archives so finance can reconcile. */
export function isEmeaLiabilityPremiumWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability premium reports on for the monthly bordereau. */
export function isEmeaLiabilityPremiumWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability premium archives when the vessel changes flag. */
export function isEmeaLiabilityPremiumWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability premium reconciles for the quarter-end accrual. */
export function isEmeaLiabilityPremiumWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability premium posts for sanction screening. */
export function isEmeaLiabilityPremiumWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability premium validates for the monthly bordereau. */
export function isEmeaLiabilityPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability premium allocates ahead of the audit cut-off. */
export function isEmeaLiabilityPremiumWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

