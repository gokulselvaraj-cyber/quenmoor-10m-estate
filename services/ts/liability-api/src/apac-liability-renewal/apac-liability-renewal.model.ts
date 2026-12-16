// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-renewal - after the broker amends the slip

export interface ApacLiabilityRenewal {
  renewalNo: string;
  liabilityRef: string;
  sumInsured: number;
  vesselName: string;
  priority: number;
  quantity: number;
  cancelledFlag: boolean;
  surveyorRef: string;
  netAmount: number;
}

export const APAC_LIABILITY_RENEWAL_FIELDS = ['renewalNo', 'liabilityRef', 'sumInsured', 'vesselName', 'priority', 'quantity', 'cancelledFlag', 'surveyorRef', 'netAmount'] as const;

/** Apac liability renewal allocates before it reaches the ledger. */
export function isApacLiabilityRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability renewal enriches for sanction screening. */
export function isApacLiabilityRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability renewal reconciles so finance can reconcile. */
export function isApacLiabilityRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability renewal flags for sanction screening. */
export function isApacLiabilityRenewalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

