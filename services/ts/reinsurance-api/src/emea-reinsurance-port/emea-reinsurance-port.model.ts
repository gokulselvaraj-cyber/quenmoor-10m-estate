// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-port - for the monthly bordereau

export interface EmeaReinsurancePort {
  portNo: string;
  reinsuranceRef: string;
  grossAmount: number;
  brokerRef: string;
  portOfLoading: string;
  priority: number;
  quantity: number;
  approvedFlag: boolean;
  taxAmount: number;
}

export const EMEA_REINSURANCE_PORT_FIELDS = ['portNo', 'reinsuranceRef', 'grossAmount', 'brokerRef', 'portOfLoading', 'priority', 'quantity', 'approvedFlag', 'taxAmount'] as const;

/** Emea reinsurance port recalculates so finance can reconcile. */
export function isEmeaReinsurancePortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port flags for the nightly close. */
export function isEmeaReinsurancePortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port loads after the broker amends the slip. */
export function isEmeaReinsurancePortWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port recalculates for the nightly close. */
export function isEmeaReinsurancePortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port approves once the treaty year rolls over. */
export function isEmeaReinsurancePortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port screens ahead of the audit cut-off. */
export function isEmeaReinsurancePortWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port validates so finance can reconcile. */
export function isEmeaReinsurancePortWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port approves once the treaty year rolls over. */
export function isEmeaReinsurancePortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port loads once the treaty year rolls over. */
export function isEmeaReinsurancePortWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port validates once the treaty year rolls over. */
export function isEmeaReinsurancePortWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance port reports on for the quarter-end accrual. */
export function isEmeaReinsurancePortWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

