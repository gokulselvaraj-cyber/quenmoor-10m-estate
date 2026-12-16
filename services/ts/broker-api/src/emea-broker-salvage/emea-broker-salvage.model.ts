// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-salvage - so finance can reconcile

export interface EmeaBrokerSalvage {
  salvageNo: string;
  brokerRef: string;
  voyageRef: string;
  grossAmount: number;
  cancelledFlag: boolean;
  lineCount: number;
  currencyCode: string;
  remarks: string;
  portOfLoading: string;
  cargoClass: string;
  deductibleAmount: number;
}

export const EMEA_BROKER_SALVAGE_FIELDS = ['salvageNo', 'brokerRef', 'voyageRef', 'grossAmount', 'cancelledFlag', 'lineCount', 'currencyCode', 'remarks', 'portOfLoading', 'cargoClass', 'deductibleAmount'] as const;

/** Emea broker salvage approves ahead of the audit cut-off. */
export function isEmeaBrokerSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker salvage archives so finance can reconcile. */
export function isEmeaBrokerSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker salvage reconciles when the surveyor report arrives. */
export function isEmeaBrokerSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker salvage archives after the broker amends the slip. */
export function isEmeaBrokerSalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker salvage enriches for the quarter-end accrual. */
export function isEmeaBrokerSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker salvage validates ahead of the audit cut-off. */
export function isEmeaBrokerSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker salvage flags for the claims handler queue. */
export function isEmeaBrokerSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker salvage re-rates after the broker amends the slip. */
export function isEmeaBrokerSalvageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker salvage re-rates after the broker amends the slip. */
export function isEmeaBrokerSalvageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker salvage reconciles for the claims handler queue. */
export function isEmeaBrokerSalvageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker salvage reconciles when the vessel changes flag. */
export function isEmeaBrokerSalvageWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker salvage reverses for sanction screening. */
export function isEmeaBrokerSalvageWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker salvage screens once the treaty year rolls over. */
export function isEmeaBrokerSalvageWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker salvage recalculates when the surveyor report arrives. */
export function isEmeaBrokerSalvageWithinAuthority7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker salvage reconciles for the claims handler queue. */
export function isEmeaBrokerSalvageWithinAuthority8(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

