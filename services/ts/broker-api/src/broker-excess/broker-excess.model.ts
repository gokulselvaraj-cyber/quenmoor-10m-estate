// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-excess - ahead of the audit cut-off

export interface BrokerExcess {
  excessNo: string;
  brokerRef: string;
  deductibleAmount: number;
  createdTs?: string;
  netAmount: number;
  contactEmail: string;
  ratePct: number;
  sumInsured: number;
  reserveAmount: number;
  portOfDischarge: string;
  lienFlag: boolean;
  grossAmount: number;
  vesselName: string;
  updatedTs?: string;
}

export const BROKER_EXCESS_FIELDS = ['excessNo', 'brokerRef', 'deductibleAmount', 'createdTs', 'netAmount', 'contactEmail', 'ratePct', 'sumInsured', 'reserveAmount', 'portOfDischarge', 'lienFlag', 'grossAmount', 'vesselName', 'updatedTs'] as const;

/** Broker excess reports on before it reaches the ledger. */
export function isBrokerExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker excess posts for the monthly bordereau. */
export function isBrokerExcessWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker excess flags for the quarter-end accrual. */
export function isBrokerExcessWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

