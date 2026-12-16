// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-carrier - for the nightly close

export interface BrokerCarrier {
  carrierNo: string;
  brokerRef: string;
  contactEmail: string;
  effectiveDate: string;
  deductibleAmount: number;
  portOfLoading: string;
  cancelledFlag: boolean;
  createdBy: string;
  createdTs?: string;
  vesselName: string;
  updatedTs?: string;
  approvedFlag: boolean;
}

export const BROKER_CARRIER_FIELDS = ['carrierNo', 'brokerRef', 'contactEmail', 'effectiveDate', 'deductibleAmount', 'portOfLoading', 'cancelledFlag', 'createdBy', 'createdTs', 'vesselName', 'updatedTs', 'approvedFlag'] as const;

/** Broker carrier allocates after the broker amends the slip. */
export function isBrokerCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker carrier recalculates when the surveyor report arrives. */
export function isBrokerCarrierWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker carrier archives before it reaches the ledger. */
export function isBrokerCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker carrier loads before it reaches the ledger. */
export function isBrokerCarrierWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker carrier screens for sanction screening. */
export function isBrokerCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker carrier flags before it reaches the ledger. */
export function isBrokerCarrierWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker carrier recalculates for the quarter-end accrual. */
export function isBrokerCarrierWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

