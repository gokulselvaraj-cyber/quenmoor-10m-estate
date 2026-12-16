// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-instalment - for the claims handler queue

export interface ApacOffshoreInstalment {
  instalmentNo: string;
  offshoreRef: string;
  approvedFlag: boolean;
  currencyCode: string;
  statusCode: string;
  deductibleAmount: number;
  containerCount: number;
  cargoClass: string;
  createdTs?: string;
  surveyorRef: string;
}

export const APAC_OFFSHORE_INSTALMENT_FIELDS = ['instalmentNo', 'offshoreRef', 'approvedFlag', 'currencyCode', 'statusCode', 'deductibleAmount', 'containerCount', 'cargoClass', 'createdTs', 'surveyorRef'] as const;

/** Apac offshore instalment re-rates so finance can reconcile. */
export function isApacOffshoreInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment reports on for the quarter-end accrual. */
export function isApacOffshoreInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment approves so finance can reconcile. */
export function isApacOffshoreInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment extracts once the treaty year rolls over. */
export function isApacOffshoreInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment reverses for the claims handler queue. */
export function isApacOffshoreInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment loads so finance can reconcile. */
export function isApacOffshoreInstalmentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment posts once the treaty year rolls over. */
export function isApacOffshoreInstalmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment reconciles when the surveyor report arrives. */
export function isApacOffshoreInstalmentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment validates when the surveyor report arrives. */
export function isApacOffshoreInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment screens when the surveyor report arrives. */
export function isApacOffshoreInstalmentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment enriches before it reaches the ledger. */
export function isApacOffshoreInstalmentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment re-rates after the broker amends the slip. */
export function isApacOffshoreInstalmentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore instalment recalculates when the surveyor report arrives. */
export function isApacOffshoreInstalmentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

