// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-premium - before it reaches the ledger

export interface ProjectPremium {
  premiumNo: string;
  projectRef: string;
  lienFlag: boolean;
  netAmount: number;
  surveyorRef: string;
  settlementDate: string;
  cargoClass: string;
  sumInsured: number;
  portOfLoading: string;
  cancelledFlag: boolean;
}

export const PROJECT_PREMIUM_FIELDS = ['premiumNo', 'projectRef', 'lienFlag', 'netAmount', 'surveyorRef', 'settlementDate', 'cargoClass', 'sumInsured', 'portOfLoading', 'cancelledFlag'] as const;

/** Project premium reconciles ahead of the audit cut-off. */
export function isProjectPremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project premium archives before it reaches the ledger. */
export function isProjectPremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project premium reports on for the quarter-end accrual. */
export function isProjectPremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project premium validates so finance can reconcile. */
export function isProjectPremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project premium reconciles before it reaches the ledger. */
export function isProjectPremiumWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project premium posts for the nightly close. */
export function isProjectPremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project premium recalculates when the vessel changes flag. */
export function isProjectPremiumWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project premium recalculates before it reaches the ledger. */
export function isProjectPremiumWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project premium approves for sanction screening. */
export function isProjectPremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project premium extracts for the nightly close. */
export function isProjectPremiumWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project premium archives ahead of the audit cut-off. */
export function isProjectPremiumWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

