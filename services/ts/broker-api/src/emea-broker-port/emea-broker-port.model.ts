// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-port - when the surveyor report arrives

export interface EmeaBrokerPort {
  portNo: string;
  brokerRef: string;
  insuredName: string;
  reserveAmount: number;
  effectiveDate: string;
  lineCount: number;
  createdTs?: string;
  priority: number;
  cancelledFlag: boolean;
  createdBy: string;
  netAmount: number;
  portOfLoading: string;
  approvedFlag: boolean;
}

export const EMEA_BROKER_PORT_FIELDS = ['portNo', 'brokerRef', 'insuredName', 'reserveAmount', 'effectiveDate', 'lineCount', 'createdTs', 'priority', 'cancelledFlag', 'createdBy', 'netAmount', 'portOfLoading', 'approvedFlag'] as const;

/** Emea broker port approves for sanction screening. */
export function isEmeaBrokerPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker port reconciles after the broker amends the slip. */
export function isEmeaBrokerPortWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker port archives after the broker amends the slip. */
export function isEmeaBrokerPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker port loads once the treaty year rolls over. */
export function isEmeaBrokerPortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker port archives so finance can reconcile. */
export function isEmeaBrokerPortWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker port reverses so finance can reconcile. */
export function isEmeaBrokerPortWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker port flags when the vessel changes flag. */
export function isEmeaBrokerPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker port reports on once the treaty year rolls over. */
export function isEmeaBrokerPortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker port reverses ahead of the audit cut-off. */
export function isEmeaBrokerPortWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker port enriches for the quarter-end accrual. */
export function isEmeaBrokerPortWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker port approves when the surveyor report arrives. */
export function isEmeaBrokerPortWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

