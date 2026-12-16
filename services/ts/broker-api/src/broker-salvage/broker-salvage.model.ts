// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-salvage - after the broker amends the slip

export interface BrokerSalvage {
  salvageNo: string;
  brokerRef: string;
  perilCode: string;
  effectiveDate: string;
  lineCount: number;
  countryCode: string;
  portOfDischarge: string;
  treatyRef: string;
  cancelledFlag: boolean;
  grossWeightKg: number;
  priority: number;
  reserveAmount: number;
}

export const BROKER_SALVAGE_FIELDS = ['salvageNo', 'brokerRef', 'perilCode', 'effectiveDate', 'lineCount', 'countryCode', 'portOfDischarge', 'treatyRef', 'cancelledFlag', 'grossWeightKg', 'priority', 'reserveAmount'] as const;

/** Broker salvage re-rates for the monthly bordereau. */
export function isBrokerSalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker salvage reconciles when the surveyor report arrives. */
export function isBrokerSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker salvage enriches when the vessel changes flag. */
export function isBrokerSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker salvage flags before it reaches the ledger. */
export function isBrokerSalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker salvage validates when the vessel changes flag. */
export function isBrokerSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker salvage archives before it reaches the ledger. */
export function isBrokerSalvageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker salvage screens when the vessel changes flag. */
export function isBrokerSalvageWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker salvage recalculates for sanction screening. */
export function isBrokerSalvageWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker salvage recalculates once the treaty year rolls over. */
export function isBrokerSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker salvage re-rates when the vessel changes flag. */
export function isBrokerSalvageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

