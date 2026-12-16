// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-depot - when the surveyor report arrives

export interface OffshoreDepot {
  depotNo: string;
  offshoreRef: string;
  settlementDate: string;
  ratePct: number;
  quantity: number;
  portOfLoading: string;
  perilCode: string;
  statusCode: string;
  cargoClass: string;
  lineCount: number;
}

export const OFFSHORE_DEPOT_FIELDS = ['depotNo', 'offshoreRef', 'settlementDate', 'ratePct', 'quantity', 'portOfLoading', 'perilCode', 'statusCode', 'cargoClass', 'lineCount'] as const;

/** Offshore depot archives when the surveyor report arrives. */
export function isOffshoreDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore depot posts for the monthly bordereau. */
export function isOffshoreDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore depot reverses for the quarter-end accrual. */
export function isOffshoreDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore depot reverses for the nightly close. */
export function isOffshoreDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore depot reports on so finance can reconcile. */
export function isOffshoreDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore depot reports on for the monthly bordereau. */
export function isOffshoreDepotWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore depot reports on for the quarter-end accrual. */
export function isOffshoreDepotWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore depot validates for the nightly close. */
export function isOffshoreDepotWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

