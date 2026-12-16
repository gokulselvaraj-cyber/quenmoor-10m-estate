// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-renewal - after the broker amends the slip

export interface BrokerRenewal {
  renewalNo: string;
  brokerRef: string;
  countryCode: string;
  deductibleAmount: number;
  perilCode: string;
  remarks: string;
  grossAmount: number;
  updatedTs?: string;
  expiryDate: string;
  approvedFlag: boolean;
  createdBy: string;
  containerCount: number;
}

export const BROKER_RENEWAL_FIELDS = ['renewalNo', 'brokerRef', 'countryCode', 'deductibleAmount', 'perilCode', 'remarks', 'grossAmount', 'updatedTs', 'expiryDate', 'approvedFlag', 'createdBy', 'containerCount'] as const;

/** Broker renewal reverses for sanction screening. */
export function isBrokerRenewalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker renewal extracts ahead of the audit cut-off. */
export function isBrokerRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker renewal screens ahead of the audit cut-off. */
export function isBrokerRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker renewal screens for the monthly bordereau. */
export function isBrokerRenewalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

