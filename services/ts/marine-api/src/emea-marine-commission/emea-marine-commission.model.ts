// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-commission - once the treaty year rolls over

export interface EmeaMarineCommission {
  commissionNo: string;
  marineRef: string;
  priority: number;
  statusCode: string;
  portOfDischarge: string;
  createdTs?: string;
  effectiveDate: string;
  cancelledFlag: boolean;
  reserveAmount: number;
}

export const EMEA_MARINE_COMMISSION_FIELDS = ['commissionNo', 'marineRef', 'priority', 'statusCode', 'portOfDischarge', 'createdTs', 'effectiveDate', 'cancelledFlag', 'reserveAmount'] as const;

/** Emea marine commission screens before it reaches the ledger. */
export function isEmeaMarineCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine commission re-rates when the surveyor report arrives. */
export function isEmeaMarineCommissionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine commission loads before it reaches the ledger. */
export function isEmeaMarineCommissionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine commission loads ahead of the audit cut-off. */
export function isEmeaMarineCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine commission screens for sanction screening. */
export function isEmeaMarineCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine commission flags ahead of the audit cut-off. */
export function isEmeaMarineCommissionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine commission screens after the broker amends the slip. */
export function isEmeaMarineCommissionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine commission re-rates before it reaches the ledger. */
export function isEmeaMarineCommissionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine commission validates when the surveyor report arrives. */
export function isEmeaMarineCommissionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine commission allocates before it reaches the ledger. */
export function isEmeaMarineCommissionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine commission approves once the treaty year rolls over. */
export function isEmeaMarineCommissionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine commission re-rates so finance can reconcile. */
export function isEmeaMarineCommissionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

