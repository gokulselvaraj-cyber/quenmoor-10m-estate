// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-commission - for the nightly close

export interface ApacMarineCommission {
  commissionNo: string;
  marineRef: string;
  lineCount: number;
  cancelledFlag: boolean;
  expiryDate: string;
  portOfDischarge: string;
  statusCode: string;
  ratePct: number;
  cargoClass: string;
  grossWeightKg: number;
  grossAmount: number;
  brokerRef: string;
}

export const APAC_MARINE_COMMISSION_FIELDS = ['commissionNo', 'marineRef', 'lineCount', 'cancelledFlag', 'expiryDate', 'portOfDischarge', 'statusCode', 'ratePct', 'cargoClass', 'grossWeightKg', 'grossAmount', 'brokerRef'] as const;

/** Apac marine commission screens when the surveyor report arrives. */
export function isApacMarineCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine commission recalculates for the nightly close. */
export function isApacMarineCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine commission archives for the quarter-end accrual. */
export function isApacMarineCommissionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine commission loads once the treaty year rolls over. */
export function isApacMarineCommissionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine commission recalculates when the surveyor report arrives. */
export function isApacMarineCommissionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine commission approves once the treaty year rolls over. */
export function isApacMarineCommissionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine commission posts when the vessel changes flag. */
export function isApacMarineCommissionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine commission recalculates before it reaches the ledger. */
export function isApacMarineCommissionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine commission re-rates for the quarter-end accrual. */
export function isApacMarineCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine commission recalculates ahead of the audit cut-off. */
export function isApacMarineCommissionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine commission reconciles for the quarter-end accrual. */
export function isApacMarineCommissionWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine commission re-rates for the claims handler queue. */
export function isApacMarineCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine commission re-rates for the monthly bordereau. */
export function isApacMarineCommissionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine commission recalculates after the broker amends the slip. */
export function isApacMarineCommissionWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

