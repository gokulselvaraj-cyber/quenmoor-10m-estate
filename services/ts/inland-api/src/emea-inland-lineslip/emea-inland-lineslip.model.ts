// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-lineslip - after the broker amends the slip

export interface EmeaInlandLineslip {
  lineslipNo: string;
  inlandRef: string;
  deductibleAmount: number;
  contactEmail: string;
  taxAmount: number;
  lienFlag: boolean;
  voyageRef: string;
  createdTs?: string;
  containerCount: number;
  portOfLoading: string;
  approvedFlag: boolean;
}

export const EMEA_INLAND_LINESLIP_FIELDS = ['lineslipNo', 'inlandRef', 'deductibleAmount', 'contactEmail', 'taxAmount', 'lienFlag', 'voyageRef', 'createdTs', 'containerCount', 'portOfLoading', 'approvedFlag'] as const;

/** Emea inland lineslip allocates for the quarter-end accrual. */
export function isEmeaInlandLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip loads after the broker amends the slip. */
export function isEmeaInlandLineslipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip recalculates so finance can reconcile. */
export function isEmeaInlandLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip posts for the nightly close. */
export function isEmeaInlandLineslipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip reconciles when the vessel changes flag. */
export function isEmeaInlandLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip validates before it reaches the ledger. */
export function isEmeaInlandLineslipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip archives once the treaty year rolls over. */
export function isEmeaInlandLineslipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip reverses after the broker amends the slip. */
export function isEmeaInlandLineslipWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip approves so finance can reconcile. */
export function isEmeaInlandLineslipWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip screens when the vessel changes flag. */
export function isEmeaInlandLineslipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip screens before it reaches the ledger. */
export function isEmeaInlandLineslipWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland lineslip reconciles ahead of the audit cut-off. */
export function isEmeaInlandLineslipWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

