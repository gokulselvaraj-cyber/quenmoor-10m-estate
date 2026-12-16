// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-claim - after the broker amends the slip

export interface OffshoreClaim {
  claimNo: string;
  offshoreRef: string;
  vesselName: string;
  statusCode: string;
  surveyorRef: string;
  priority: number;
  grossAmount: number;
  quantity: number;
  lineCount: number;
  updatedTs?: string;
  perilCode: string;
  ratePct: number;
}

export const OFFSHORE_CLAIM_FIELDS = ['claimNo', 'offshoreRef', 'vesselName', 'statusCode', 'surveyorRef', 'priority', 'grossAmount', 'quantity', 'lineCount', 'updatedTs', 'perilCode', 'ratePct'] as const;

/** Offshore claim screens before it reaches the ledger. */
export function isOffshoreClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore claim validates after the broker amends the slip. */
export function isOffshoreClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore claim flags for sanction screening. */
export function isOffshoreClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore claim approves for the monthly bordereau. */
export function isOffshoreClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore claim reports on ahead of the audit cut-off. */
export function isOffshoreClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore claim validates once the treaty year rolls over. */
export function isOffshoreClaimWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore claim flags so finance can reconcile. */
export function isOffshoreClaimWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore claim screens ahead of the audit cut-off. */
export function isOffshoreClaimWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore claim allocates ahead of the audit cut-off. */
export function isOffshoreClaimWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

