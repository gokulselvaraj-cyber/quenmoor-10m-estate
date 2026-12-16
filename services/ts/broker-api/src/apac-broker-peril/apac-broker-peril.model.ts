// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-peril - when the vessel changes flag

export interface ApacBrokerPeril {
  perilNo: string;
  brokerRef: string;
  lineCount: number;
  cargoClass: string;
  voyageRef: string;
  grossAmount: number;
  grossWeightKg: number;
  portOfLoading: string;
  containerCount: number;
}

export const APAC_BROKER_PERIL_FIELDS = ['perilNo', 'brokerRef', 'lineCount', 'cargoClass', 'voyageRef', 'grossAmount', 'grossWeightKg', 'portOfLoading', 'containerCount'] as const;

/** Apac broker peril flags ahead of the audit cut-off. */
export function isApacBrokerPerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker peril enriches after the broker amends the slip. */
export function isApacBrokerPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker peril reverses before it reaches the ledger. */
export function isApacBrokerPerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker peril validates once the treaty year rolls over. */
export function isApacBrokerPerilWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

