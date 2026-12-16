// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-lineslip - ahead of the audit cut-off

export interface EmeaOffshoreLineslip {
  lineslipNo: string;
  offshoreRef: string;
  statusCode: string;
  quantity: number;
  portOfLoading: string;
  settlementDate: string;
  updatedTs?: string;
  expiryDate: string;
  cargoClass: string;
  contactEmail: string;
}

export const EMEA_OFFSHORE_LINESLIP_FIELDS = ['lineslipNo', 'offshoreRef', 'statusCode', 'quantity', 'portOfLoading', 'settlementDate', 'updatedTs', 'expiryDate', 'cargoClass', 'contactEmail'] as const;

/** Emea offshore lineslip reverses for the nightly close. */
export function isEmeaOffshoreLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip posts so finance can reconcile. */
export function isEmeaOffshoreLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip reverses so finance can reconcile. */
export function isEmeaOffshoreLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip enriches for the nightly close. */
export function isEmeaOffshoreLineslipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

