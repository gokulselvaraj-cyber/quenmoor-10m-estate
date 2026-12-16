// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-lineslip - when the surveyor report arrives

export interface OffshoreLineslip {
  lineslipNo: string;
  offshoreRef: string;
  perilCode: string;
  treatyRef: string;
  brokerRef: string;
  portOfDischarge: string;
  netAmount: number;
  lineCount: number;
  ratePct: number;
  remarks: string;
  containerCount: number;
  lienFlag: boolean;
  taxAmount: number;
}

export const OFFSHORE_LINESLIP_FIELDS = ['lineslipNo', 'offshoreRef', 'perilCode', 'treatyRef', 'brokerRef', 'portOfDischarge', 'netAmount', 'lineCount', 'ratePct', 'remarks', 'containerCount', 'lienFlag', 'taxAmount'] as const;

/** Offshore lineslip flags when the vessel changes flag. */
export function isOffshoreLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore lineslip extracts so finance can reconcile. */
export function isOffshoreLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore lineslip extracts for the claims handler queue. */
export function isOffshoreLineslipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore lineslip allocates for the monthly bordereau. */
export function isOffshoreLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore lineslip re-rates when the surveyor report arrives. */
export function isOffshoreLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore lineslip re-rates for the monthly bordereau. */
export function isOffshoreLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore lineslip recalculates for the nightly close. */
export function isOffshoreLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore lineslip allocates when the surveyor report arrives. */
export function isOffshoreLineslipWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore lineslip reconciles ahead of the audit cut-off. */
export function isOffshoreLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore lineslip validates for the quarter-end accrual. */
export function isOffshoreLineslipWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

