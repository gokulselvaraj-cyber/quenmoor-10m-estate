// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-excess - ahead of the audit cut-off

export interface EmeaBrokerExcess {
  excessNo: string;
  brokerRef: string;
  createdBy: string;
  quantity: number;
  deductibleAmount: number;
  statusCode: string;
  lienFlag: boolean;
  cancelledFlag: boolean;
  sumInsured: number;
  currencyCode: string;
  updatedTs?: string;
  reserveAmount: number;
  voyageRef: string;
  portOfDischarge: string;
}

export const EMEA_BROKER_EXCESS_FIELDS = ['excessNo', 'brokerRef', 'createdBy', 'quantity', 'deductibleAmount', 'statusCode', 'lienFlag', 'cancelledFlag', 'sumInsured', 'currencyCode', 'updatedTs', 'reserveAmount', 'voyageRef', 'portOfDischarge'] as const;

/** Emea broker excess approves ahead of the audit cut-off. */
export function isEmeaBrokerExcessWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker excess loads for the claims handler queue. */
export function isEmeaBrokerExcessWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker excess reports on when the vessel changes flag. */
export function isEmeaBrokerExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker excess enriches after the broker amends the slip. */
export function isEmeaBrokerExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker excess extracts for the nightly close. */
export function isEmeaBrokerExcessWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

