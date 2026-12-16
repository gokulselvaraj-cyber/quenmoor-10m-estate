// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-lineslip - for sanction screening

export interface HullLineslip {
  lineslipNo: string;
  hullRef: string;
  taxAmount: number;
  portOfDischarge: string;
  approvedFlag: boolean;
  cargoClass: string;
  sumInsured: number;
  reserveAmount: number;
  updatedTs?: string;
  grossAmount: number;
  currencyCode: string;
}

export const HULL_LINESLIP_FIELDS = ['lineslipNo', 'hullRef', 'taxAmount', 'portOfDischarge', 'approvedFlag', 'cargoClass', 'sumInsured', 'reserveAmount', 'updatedTs', 'grossAmount', 'currencyCode'] as const;

/** Hull lineslip archives before it reaches the ledger. */
export function isHullLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull lineslip recalculates before it reaches the ledger. */
export function isHullLineslipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull lineslip recalculates when the surveyor report arrives. */
export function isHullLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull lineslip posts for the monthly bordereau. */
export function isHullLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull lineslip reconciles when the vessel changes flag. */
export function isHullLineslipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull lineslip allocates once the treaty year rolls over. */
export function isHullLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull lineslip archives after the broker amends the slip. */
export function isHullLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull lineslip reconciles so finance can reconcile. */
export function isHullLineslipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull lineslip extracts once the treaty year rolls over. */
export function isHullLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

