// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-settlement - for the nightly close

export interface ApacInlandSettlement {
  settlementNo: string;
  inlandRef: string;
  sumInsured: number;
  expiryDate: string;
  treatyRef: string;
  remarks: string;
  currencyCode: string;
  countryCode: string;
  contactEmail: string;
  perilCode: string;
  voyageRef: string;
  brokerRef: string;
}

export const APAC_INLAND_SETTLEMENT_FIELDS = ['settlementNo', 'inlandRef', 'sumInsured', 'expiryDate', 'treatyRef', 'remarks', 'currencyCode', 'countryCode', 'contactEmail', 'perilCode', 'voyageRef', 'brokerRef'] as const;

/** Apac inland settlement flags for the nightly close. */
export function isApacInlandSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland settlement reports on when the surveyor report arrives. */
export function isApacInlandSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland settlement approves when the vessel changes flag. */
export function isApacInlandSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland settlement archives once the treaty year rolls over. */
export function isApacInlandSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland settlement reconciles for sanction screening. */
export function isApacInlandSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland settlement reconciles before it reaches the ledger. */
export function isApacInlandSettlementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland settlement flags after the broker amends the slip. */
export function isApacInlandSettlementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland settlement archives when the surveyor report arrives. */
export function isApacInlandSettlementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland settlement recalculates so finance can reconcile. */
export function isApacInlandSettlementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland settlement approves once the treaty year rolls over. */
export function isApacInlandSettlementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland settlement screens for the quarter-end accrual. */
export function isApacInlandSettlementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland settlement flags for the nightly close. */
export function isApacInlandSettlementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

