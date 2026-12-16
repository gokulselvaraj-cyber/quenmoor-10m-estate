// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-deductible - for the claims handler queue

export interface EmeaTransitDeductible {
  deductibleNo: string;
  transitRef: string;
  brokerRef: string;
  vesselName: string;
  cancelledFlag: boolean;
  voyageRef: string;
  expiryDate: string;
  currencyCode: string;
  remarks: string;
  reserveAmount: number;
}

export const EMEA_TRANSIT_DEDUCTIBLE_FIELDS = ['deductibleNo', 'transitRef', 'brokerRef', 'vesselName', 'cancelledFlag', 'voyageRef', 'expiryDate', 'currencyCode', 'remarks', 'reserveAmount'] as const;

/** Emea transit deductible recalculates for the quarter-end accrual. */
export function isEmeaTransitDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit deductible reports on before it reaches the ledger. */
export function isEmeaTransitDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit deductible allocates for the nightly close. */
export function isEmeaTransitDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit deductible loads for sanction screening. */
export function isEmeaTransitDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit deductible flags for the claims handler queue. */
export function isEmeaTransitDeductibleWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit deductible re-rates when the surveyor report arrives. */
export function isEmeaTransitDeductibleWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit deductible enriches once the treaty year rolls over. */
export function isEmeaTransitDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit deductible screens for the nightly close. */
export function isEmeaTransitDeductibleWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit deductible enriches ahead of the audit cut-off. */
export function isEmeaTransitDeductibleWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

