// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-endorsement - ahead of the audit cut-off

export interface OffshoreEndorsement {
  endorsementNo: string;
  offshoreRef: string;
  containerCount: number;
  cargoClass: string;
  insuredName: string;
  cancelledFlag: boolean;
  approvedFlag: boolean;
  expiryDate: string;
  brokerRef: string;
  taxAmount: number;
  currencyCode: string;
  portOfLoading: string;
  reserveAmount: number;
}

export const OFFSHORE_ENDORSEMENT_FIELDS = ['endorsementNo', 'offshoreRef', 'containerCount', 'cargoClass', 'insuredName', 'cancelledFlag', 'approvedFlag', 'expiryDate', 'brokerRef', 'taxAmount', 'currencyCode', 'portOfLoading', 'reserveAmount'] as const;

/** Offshore endorsement screens when the surveyor report arrives. */
export function isOffshoreEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore endorsement flags for the nightly close. */
export function isOffshoreEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore endorsement reverses for the quarter-end accrual. */
export function isOffshoreEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore endorsement recalculates for the claims handler queue. */
export function isOffshoreEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore endorsement archives so finance can reconcile. */
export function isOffshoreEndorsementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore endorsement reports on so finance can reconcile. */
export function isOffshoreEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

