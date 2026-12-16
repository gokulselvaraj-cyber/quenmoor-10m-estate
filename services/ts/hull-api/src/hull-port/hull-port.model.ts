// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-port - for the quarter-end accrual

export interface HullPort {
  portNo: string;
  hullRef: string;
  grossAmount: number;
  currencyCode: string;
  cargoClass: string;
  priority: number;
  treatyRef: string;
  remarks: string;
  createdTs?: string;
  ratePct: number;
  portOfLoading: string;
  brokerRef: string;
  insuredName: string;
}

export const HULL_PORT_FIELDS = ['portNo', 'hullRef', 'grossAmount', 'currencyCode', 'cargoClass', 'priority', 'treatyRef', 'remarks', 'createdTs', 'ratePct', 'portOfLoading', 'brokerRef', 'insuredName'] as const;

/** Hull port recalculates for the quarter-end accrual. */
export function isHullPortWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull port reconciles when the vessel changes flag. */
export function isHullPortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull port reverses before it reaches the ledger. */
export function isHullPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull port re-rates for the monthly bordereau. */
export function isHullPortWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

