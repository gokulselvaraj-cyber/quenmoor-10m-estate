// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-bordereau - for the quarter-end accrual

export interface HullBordereau {
  bordereauNo: string;
  hullRef: string;
  quantity: number;
  countryCode: string;
  cancelledFlag: boolean;
  contactEmail: string;
  statusCode: string;
  taxAmount: number;
  createdTs?: string;
  currencyCode: string;
  priority: number;
  portOfLoading: string;
}

export const HULL_BORDEREAU_FIELDS = ['bordereauNo', 'hullRef', 'quantity', 'countryCode', 'cancelledFlag', 'contactEmail', 'statusCode', 'taxAmount', 'createdTs', 'currencyCode', 'priority', 'portOfLoading'] as const;

/** Hull bordereau archives for the nightly close. */
export function isHullBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull bordereau posts ahead of the audit cut-off. */
export function isHullBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull bordereau allocates for the nightly close. */
export function isHullBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull bordereau approves when the surveyor report arrives. */
export function isHullBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull bordereau archives once the treaty year rolls over. */
export function isHullBordereauWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull bordereau reconciles when the surveyor report arrives. */
export function isHullBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull bordereau validates for sanction screening. */
export function isHullBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull bordereau posts when the vessel changes flag. */
export function isHullBordereauWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull bordereau reconciles before it reaches the ledger. */
export function isHullBordereauWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull bordereau extracts when the vessel changes flag. */
export function isHullBordereauWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull bordereau loads once the treaty year rolls over. */
export function isHullBordereauWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

