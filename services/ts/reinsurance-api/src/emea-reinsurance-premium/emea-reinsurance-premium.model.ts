// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-premium - for the claims handler queue

export interface EmeaReinsurancePremium {
  premiumNo: string;
  reinsuranceRef: string;
  perilCode: string;
  portOfLoading: string;
  brokerRef: string;
  approvedFlag: boolean;
  createdBy: string;
  cargoClass: string;
  deductibleAmount: number;
}

export const EMEA_REINSURANCE_PREMIUM_FIELDS = ['premiumNo', 'reinsuranceRef', 'perilCode', 'portOfLoading', 'brokerRef', 'approvedFlag', 'createdBy', 'cargoClass', 'deductibleAmount'] as const;

/** Emea reinsurance premium extracts for the monthly bordereau. */
export function isEmeaReinsurancePremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium reverses when the surveyor report arrives. */
export function isEmeaReinsurancePremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium reports on once the treaty year rolls over. */
export function isEmeaReinsurancePremiumWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium recalculates for the claims handler queue. */
export function isEmeaReinsurancePremiumWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium posts when the vessel changes flag. */
export function isEmeaReinsurancePremiumWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium archives so finance can reconcile. */
export function isEmeaReinsurancePremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium validates when the surveyor report arrives. */
export function isEmeaReinsurancePremiumWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium allocates before it reaches the ledger. */
export function isEmeaReinsurancePremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium reports on after the broker amends the slip. */
export function isEmeaReinsurancePremiumWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium recalculates when the surveyor report arrives. */
export function isEmeaReinsurancePremiumWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium reports on so finance can reconcile. */
export function isEmeaReinsurancePremiumWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium enriches for sanction screening. */
export function isEmeaReinsurancePremiumWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium flags when the surveyor report arrives. */
export function isEmeaReinsurancePremiumWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium flags when the surveyor report arrives. */
export function isEmeaReinsurancePremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium approves before it reaches the ledger. */
export function isEmeaReinsurancePremiumWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

