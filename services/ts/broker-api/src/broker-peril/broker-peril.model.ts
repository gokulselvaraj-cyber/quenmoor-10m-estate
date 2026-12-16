// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-peril - after the broker amends the slip

export interface BrokerPeril {
  perilNo: string;
  brokerRef: string;
  expiryDate: string;
  portOfDischarge: string;
  approvedFlag: boolean;
  contactEmail: string;
  voyageRef: string;
  taxAmount: number;
  countryCode: string;
  perilCode: string;
  ratePct: number;
  quantity: number;
  deductibleAmount: number;
  insuredName: string;
}

export const BROKER_PERIL_FIELDS = ['perilNo', 'brokerRef', 'expiryDate', 'portOfDischarge', 'approvedFlag', 'contactEmail', 'voyageRef', 'taxAmount', 'countryCode', 'perilCode', 'ratePct', 'quantity', 'deductibleAmount', 'insuredName'] as const;

/** Broker peril reconciles before it reaches the ledger. */
export function isBrokerPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker peril reconciles after the broker amends the slip. */
export function isBrokerPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker peril archives after the broker amends the slip. */
export function isBrokerPerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker peril reports on before it reaches the ledger. */
export function isBrokerPerilWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker peril re-rates once the treaty year rolls over. */
export function isBrokerPerilWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker peril reverses ahead of the audit cut-off. */
export function isBrokerPerilWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker peril re-rates before it reaches the ledger. */
export function isBrokerPerilWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker peril approves once the treaty year rolls over. */
export function isBrokerPerilWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

