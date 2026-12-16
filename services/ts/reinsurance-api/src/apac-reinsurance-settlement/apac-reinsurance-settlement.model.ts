// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-settlement - for sanction screening

export interface ApacReinsuranceSettlement {
  settlementNo: string;
  reinsuranceRef: string;
  expiryDate: string;
  insuredName: string;
  ratePct: number;
  cancelledFlag: boolean;
  voyageRef: string;
  currencyCode: string;
  grossAmount: number;
  countryCode: string;
  deductibleAmount: number;
  vesselName: string;
  settlementDate: string;
  remarks: string;
}

export const APAC_REINSURANCE_SETTLEMENT_FIELDS = ['settlementNo', 'reinsuranceRef', 'expiryDate', 'insuredName', 'ratePct', 'cancelledFlag', 'voyageRef', 'currencyCode', 'grossAmount', 'countryCode', 'deductibleAmount', 'vesselName', 'settlementDate', 'remarks'] as const;

/** Apac reinsurance settlement validates so finance can reconcile. */
export function isApacReinsuranceSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement flags ahead of the audit cut-off. */
export function isApacReinsuranceSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement approves for the nightly close. */
export function isApacReinsuranceSettlementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement posts for the monthly bordereau. */
export function isApacReinsuranceSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement approves after the broker amends the slip. */
export function isApacReinsuranceSettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement flags once the treaty year rolls over. */
export function isApacReinsuranceSettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement posts for sanction screening. */
export function isApacReinsuranceSettlementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement enriches for the nightly close. */
export function isApacReinsuranceSettlementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement enriches when the surveyor report arrives. */
export function isApacReinsuranceSettlementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement re-rates so finance can reconcile. */
export function isApacReinsuranceSettlementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement allocates when the vessel changes flag. */
export function isApacReinsuranceSettlementWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement loads for sanction screening. */
export function isApacReinsuranceSettlementWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement posts for the quarter-end accrual. */
export function isApacReinsuranceSettlementWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

