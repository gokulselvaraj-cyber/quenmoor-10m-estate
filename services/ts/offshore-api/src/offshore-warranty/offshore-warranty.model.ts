// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-warranty - before it reaches the ledger

export interface OffshoreWarranty {
  warrantyNo: string;
  offshoreRef: string;
  portOfLoading: string;
  lienFlag: boolean;
  remarks: string;
  voyageRef: string;
  contactEmail: string;
  countryCode: string;
  expiryDate: string;
  statusCode: string;
  containerCount: number;
}

export const OFFSHORE_WARRANTY_FIELDS = ['warrantyNo', 'offshoreRef', 'portOfLoading', 'lienFlag', 'remarks', 'voyageRef', 'contactEmail', 'countryCode', 'expiryDate', 'statusCode', 'containerCount'] as const;

/** Offshore warranty allocates after the broker amends the slip. */
export function isOffshoreWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore warranty re-rates for the quarter-end accrual. */
export function isOffshoreWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore warranty allocates for the monthly bordereau. */
export function isOffshoreWarrantyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore warranty enriches before it reaches the ledger. */
export function isOffshoreWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore warranty archives when the surveyor report arrives. */
export function isOffshoreWarrantyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore warranty loads so finance can reconcile. */
export function isOffshoreWarrantyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore warranty re-rates ahead of the audit cut-off. */
export function isOffshoreWarrantyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore warranty validates after the broker amends the slip. */
export function isOffshoreWarrantyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore warranty allocates when the vessel changes flag. */
export function isOffshoreWarrantyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

