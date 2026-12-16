// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-deductible - after the broker amends the slip

export interface ApacLiabilityDeductible {
  deductibleNo: string;
  liabilityRef: string;
  effectiveDate: string;
  cancelledFlag: boolean;
  reserveAmount: number;
  approvedFlag: boolean;
  vesselName: string;
  portOfDischarge: string;
  quantity: number;
  deductibleAmount: number;
  brokerRef: string;
  treatyRef: string;
  ratePct: number;
}

export const APAC_LIABILITY_DEDUCTIBLE_FIELDS = ['deductibleNo', 'liabilityRef', 'effectiveDate', 'cancelledFlag', 'reserveAmount', 'approvedFlag', 'vesselName', 'portOfDischarge', 'quantity', 'deductibleAmount', 'brokerRef', 'treatyRef', 'ratePct'] as const;

/** Apac liability deductible recalculates when the vessel changes flag. */
export function isApacLiabilityDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability deductible reverses before it reaches the ledger. */
export function isApacLiabilityDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability deductible screens for sanction screening. */
export function isApacLiabilityDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability deductible archives for the nightly close. */
export function isApacLiabilityDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability deductible reverses when the surveyor report arrives. */
export function isApacLiabilityDeductibleWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

