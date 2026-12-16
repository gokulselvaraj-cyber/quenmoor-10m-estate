// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-retrocession - for the quarter-end accrual

export interface OffshoreRetrocession {
  retrocessionNo: string;
  offshoreRef: string;
  lienFlag: boolean;
  approvedFlag: boolean;
  quantity: number;
  priority: number;
  statusCode: string;
  settlementDate: string;
  brokerRef: string;
  deductibleAmount: number;
  countryCode: string;
}

export const OFFSHORE_RETROCESSION_FIELDS = ['retrocessionNo', 'offshoreRef', 'lienFlag', 'approvedFlag', 'quantity', 'priority', 'statusCode', 'settlementDate', 'brokerRef', 'deductibleAmount', 'countryCode'] as const;

/** Offshore retrocession validates after the broker amends the slip. */
export function isOffshoreRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore retrocession flags for the quarter-end accrual. */
export function isOffshoreRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore retrocession reverses for sanction screening. */
export function isOffshoreRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore retrocession recalculates for the monthly bordereau. */
export function isOffshoreRetrocessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

