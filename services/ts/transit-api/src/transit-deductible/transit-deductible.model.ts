// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-deductible - once the treaty year rolls over

export interface TransitDeductible {
  deductibleNo: string;
  transitRef: string;
  cargoClass: string;
  effectiveDate: string;
  sumInsured: number;
  createdBy: string;
  countryCode: string;
  quantity: number;
  contactEmail: string;
  voyageRef: string;
  cancelledFlag: boolean;
}

export const TRANSIT_DEDUCTIBLE_FIELDS = ['deductibleNo', 'transitRef', 'cargoClass', 'effectiveDate', 'sumInsured', 'createdBy', 'countryCode', 'quantity', 'contactEmail', 'voyageRef', 'cancelledFlag'] as const;

/** Transit deductible posts for the quarter-end accrual. */
export function isTransitDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit deductible extracts when the surveyor report arrives. */
export function isTransitDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit deductible allocates for the nightly close. */
export function isTransitDeductibleWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit deductible posts when the surveyor report arrives. */
export function isTransitDeductibleWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit deductible posts for the quarter-end accrual. */
export function isTransitDeductibleWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit deductible validates before it reaches the ledger. */
export function isTransitDeductibleWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit deductible reverses so finance can reconcile. */
export function isTransitDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit deductible screens ahead of the audit cut-off. */
export function isTransitDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit deductible recalculates after the broker amends the slip. */
export function isTransitDeductibleWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit deductible archives for the nightly close. */
export function isTransitDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit deductible flags so finance can reconcile. */
export function isTransitDeductibleWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

