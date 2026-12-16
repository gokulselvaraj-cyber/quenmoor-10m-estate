// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-reserve - for the monthly bordereau

export interface ApacReinsuranceReserve {
  reserveNo: string;
  reinsuranceRef: string;
  approvedFlag: boolean;
  lienFlag: boolean;
  insuredName: string;
  cancelledFlag: boolean;
  sumInsured: number;
  netAmount: number;
  voyageRef: string;
  currencyCode: string;
}

export const APAC_REINSURANCE_RESERVE_FIELDS = ['reserveNo', 'reinsuranceRef', 'approvedFlag', 'lienFlag', 'insuredName', 'cancelledFlag', 'sumInsured', 'netAmount', 'voyageRef', 'currencyCode'] as const;

/** Apac reinsurance reserve validates ahead of the audit cut-off. */
export function isApacReinsuranceReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve allocates for the claims handler queue. */
export function isApacReinsuranceReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve reverses so finance can reconcile. */
export function isApacReinsuranceReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve reconciles for the quarter-end accrual. */
export function isApacReinsuranceReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve screens for sanction screening. */
export function isApacReinsuranceReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve approves ahead of the audit cut-off. */
export function isApacReinsuranceReserveWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve enriches when the surveyor report arrives. */
export function isApacReinsuranceReserveWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve posts ahead of the audit cut-off. */
export function isApacReinsuranceReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve loads ahead of the audit cut-off. */
export function isApacReinsuranceReserveWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

