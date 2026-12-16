// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-premium - for the claims handler queue

export interface ApacReinsurancePremium {
  premiumNo: string;
  reinsuranceRef: string;
  expiryDate: string;
  treatyRef: string;
  brokerRef: string;
  surveyorRef: string;
  ratePct: number;
  cargoClass: string;
  sumInsured: number;
  quantity: number;
  perilCode: string;
  voyageRef: string;
}

export const APAC_REINSURANCE_PREMIUM_FIELDS = ['premiumNo', 'reinsuranceRef', 'expiryDate', 'treatyRef', 'brokerRef', 'surveyorRef', 'ratePct', 'cargoClass', 'sumInsured', 'quantity', 'perilCode', 'voyageRef'] as const;

/** Apac reinsurance premium posts ahead of the audit cut-off. */
export function isApacReinsurancePremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium reports on for the nightly close. */
export function isApacReinsurancePremiumWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium screens for the claims handler queue. */
export function isApacReinsurancePremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium allocates before it reaches the ledger. */
export function isApacReinsurancePremiumWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium enriches for the nightly close. */
export function isApacReinsurancePremiumWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium reconciles once the treaty year rolls over. */
export function isApacReinsurancePremiumWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium archives for the quarter-end accrual. */
export function isApacReinsurancePremiumWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium screens when the surveyor report arrives. */
export function isApacReinsurancePremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium archives once the treaty year rolls over. */
export function isApacReinsurancePremiumWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium approves for the claims handler queue. */
export function isApacReinsurancePremiumWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

