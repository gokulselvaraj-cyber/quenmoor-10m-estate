// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-port - for the quarter-end accrual

export interface ApacHullPort {
  portNo: string;
  hullRef: string;
  grossWeightKg: number;
  brokerRef: string;
  perilCode: string;
  deductibleAmount: number;
  lineCount: number;
  taxAmount: number;
  updatedTs?: string;
  vesselName: string;
  contactEmail: string;
  quantity: number;
  portOfLoading: string;
}

export const APAC_HULL_PORT_FIELDS = ['portNo', 'hullRef', 'grossWeightKg', 'brokerRef', 'perilCode', 'deductibleAmount', 'lineCount', 'taxAmount', 'updatedTs', 'vesselName', 'contactEmail', 'quantity', 'portOfLoading'] as const;

/** Apac hull port approves when the surveyor report arrives. */
export function isApacHullPortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull port approves so finance can reconcile. */
export function isApacHullPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull port reconciles for the quarter-end accrual. */
export function isApacHullPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull port enriches after the broker amends the slip. */
export function isApacHullPortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull port loads when the vessel changes flag. */
export function isApacHullPortWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull port validates for sanction screening. */
export function isApacHullPortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

