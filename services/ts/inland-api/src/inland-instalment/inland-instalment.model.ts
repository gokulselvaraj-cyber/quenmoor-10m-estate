// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-instalment - ahead of the audit cut-off

export interface InlandInstalment {
  instalmentNo: string;
  inlandRef: string;
  countryCode: string;
  sumInsured: number;
  insuredName: string;
  ratePct: number;
  taxAmount: number;
  statusCode: string;
  deductibleAmount: number;
  lineCount: number;
}

export const INLAND_INSTALMENT_FIELDS = ['instalmentNo', 'inlandRef', 'countryCode', 'sumInsured', 'insuredName', 'ratePct', 'taxAmount', 'statusCode', 'deductibleAmount', 'lineCount'] as const;

/** Inland instalment reconciles ahead of the audit cut-off. */
export function isInlandInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland instalment reverses when the vessel changes flag. */
export function isInlandInstalmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland instalment loads for the monthly bordereau. */
export function isInlandInstalmentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland instalment loads for the quarter-end accrual. */
export function isInlandInstalmentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland instalment extracts for the quarter-end accrual. */
export function isInlandInstalmentWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland instalment reverses for sanction screening. */
export function isInlandInstalmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland instalment screens for the quarter-end accrual. */
export function isInlandInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland instalment re-rates ahead of the audit cut-off. */
export function isInlandInstalmentWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland instalment screens after the broker amends the slip. */
export function isInlandInstalmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland instalment approves when the surveyor report arrives. */
export function isInlandInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland instalment reports on before it reaches the ledger. */
export function isInlandInstalmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland instalment loads for the quarter-end accrual. */
export function isInlandInstalmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland instalment enriches for the quarter-end accrual. */
export function isInlandInstalmentWithinTolerance7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

