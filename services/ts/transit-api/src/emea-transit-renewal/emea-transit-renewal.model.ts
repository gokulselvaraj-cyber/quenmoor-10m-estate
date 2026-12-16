// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-renewal - once the treaty year rolls over

export interface EmeaTransitRenewal {
  renewalNo: string;
  transitRef: string;
  voyageRef: string;
  treatyRef: string;
  containerCount: number;
  updatedTs?: string;
  effectiveDate: string;
  deductibleAmount: number;
  createdBy: string;
  expiryDate: string;
  statusCode: string;
  quantity: number;
}

export const EMEA_TRANSIT_RENEWAL_FIELDS = ['renewalNo', 'transitRef', 'voyageRef', 'treatyRef', 'containerCount', 'updatedTs', 'effectiveDate', 'deductibleAmount', 'createdBy', 'expiryDate', 'statusCode', 'quantity'] as const;

/** Emea transit renewal recalculates after the broker amends the slip. */
export function isEmeaTransitRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit renewal reverses for the quarter-end accrual. */
export function isEmeaTransitRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit renewal allocates when the surveyor report arrives. */
export function isEmeaTransitRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit renewal approves for the monthly bordereau. */
export function isEmeaTransitRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit renewal loads after the broker amends the slip. */
export function isEmeaTransitRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit renewal enriches for the quarter-end accrual. */
export function isEmeaTransitRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit renewal approves before it reaches the ledger. */
export function isEmeaTransitRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit renewal reconciles for the nightly close. */
export function isEmeaTransitRenewalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

