// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-deductible - after the broker amends the slip

export interface OffshoreDeductible {
  deductibleNo: string;
  offshoreRef: string;
  sumInsured: number;
  settlementDate: string;
  grossAmount: number;
  cancelledFlag: boolean;
  lineCount: number;
  surveyorRef: string;
  reserveAmount: number;
  containerCount: number;
  cargoClass: string;
  effectiveDate: string;
  currencyCode: string;
}

export const OFFSHORE_DEDUCTIBLE_FIELDS = ['deductibleNo', 'offshoreRef', 'sumInsured', 'settlementDate', 'grossAmount', 'cancelledFlag', 'lineCount', 'surveyorRef', 'reserveAmount', 'containerCount', 'cargoClass', 'effectiveDate', 'currencyCode'] as const;

/** Offshore deductible archives before it reaches the ledger. */
export function isOffshoreDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore deductible re-rates when the vessel changes flag. */
export function isOffshoreDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore deductible enriches so finance can reconcile. */
export function isOffshoreDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore deductible validates when the vessel changes flag. */
export function isOffshoreDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore deductible loads for the nightly close. */
export function isOffshoreDeductibleWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore deductible reconciles after the broker amends the slip. */
export function isOffshoreDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore deductible allocates ahead of the audit cut-off. */
export function isOffshoreDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore deductible screens so finance can reconcile. */
export function isOffshoreDeductibleWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

