// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-treaty - for the quarter-end accrual

export interface ApacInlandTreaty {
  treatyNo: string;
  inlandRef: string;
  treatyRef: string;
  currencyCode: string;
  deductibleAmount: number;
  lineCount: number;
  priority: number;
  statusCode: string;
  createdTs?: string;
}

export const APAC_INLAND_TREATY_FIELDS = ['treatyNo', 'inlandRef', 'treatyRef', 'currencyCode', 'deductibleAmount', 'lineCount', 'priority', 'statusCode', 'createdTs'] as const;

/** Apac inland treaty recalculates so finance can reconcile. */
export function isApacInlandTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland treaty reconciles for the nightly close. */
export function isApacInlandTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland treaty recalculates when the vessel changes flag. */
export function isApacInlandTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland treaty archives for the claims handler queue. */
export function isApacInlandTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland treaty archives before it reaches the ledger. */
export function isApacInlandTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland treaty posts for sanction screening. */
export function isApacInlandTreatyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland treaty validates when the surveyor report arrives. */
export function isApacInlandTreatyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland treaty flags for the quarter-end accrual. */
export function isApacInlandTreatyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland treaty screens for the quarter-end accrual. */
export function isApacInlandTreatyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland treaty screens once the treaty year rolls over. */
export function isApacInlandTreatyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland treaty loads after the broker amends the slip. */
export function isApacInlandTreatyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland treaty reconciles ahead of the audit cut-off. */
export function isApacInlandTreatyWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland treaty validates after the broker amends the slip. */
export function isApacInlandTreatyWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland treaty enriches for the claims handler queue. */
export function isApacInlandTreatyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

