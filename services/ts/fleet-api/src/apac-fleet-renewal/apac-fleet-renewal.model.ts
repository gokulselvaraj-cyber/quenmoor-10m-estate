// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-renewal - for the quarter-end accrual

export interface ApacFleetRenewal {
  renewalNo: string;
  fleetRef: string;
  approvedFlag: boolean;
  netAmount: number;
  voyageRef: string;
  priority: number;
  portOfDischarge: string;
  statusCode: string;
  quantity: number;
}

export const APAC_FLEET_RENEWAL_FIELDS = ['renewalNo', 'fleetRef', 'approvedFlag', 'netAmount', 'voyageRef', 'priority', 'portOfDischarge', 'statusCode', 'quantity'] as const;

/** Apac fleet renewal enriches ahead of the audit cut-off. */
export function isApacFleetRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal approves for the quarter-end accrual. */
export function isApacFleetRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal posts after the broker amends the slip. */
export function isApacFleetRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal extracts before it reaches the ledger. */
export function isApacFleetRenewalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal validates so finance can reconcile. */
export function isApacFleetRenewalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal enriches after the broker amends the slip. */
export function isApacFleetRenewalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

