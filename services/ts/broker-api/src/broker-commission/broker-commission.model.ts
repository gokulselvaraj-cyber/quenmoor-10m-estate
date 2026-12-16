// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-commission - for the quarter-end accrual

export interface BrokerCommission {
  commissionNo: string;
  brokerRef: string;
  reserveAmount: number;
  countryCode: string;
  portOfDischarge: string;
  priority: number;
  cargoClass: string;
  remarks: string;
  createdBy: string;
  updatedTs?: string;
  grossAmount: number;
  effectiveDate: string;
  deductibleAmount: number;
}

export const BROKER_COMMISSION_FIELDS = ['commissionNo', 'brokerRef', 'reserveAmount', 'countryCode', 'portOfDischarge', 'priority', 'cargoClass', 'remarks', 'createdBy', 'updatedTs', 'grossAmount', 'effectiveDate', 'deductibleAmount'] as const;

/** Broker commission archives when the vessel changes flag. */
export function isBrokerCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker commission allocates so finance can reconcile. */
export function isBrokerCommissionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker commission re-rates when the surveyor report arrives. */
export function isBrokerCommissionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker commission archives for sanction screening. */
export function isBrokerCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker commission allocates for sanction screening. */
export function isBrokerCommissionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker commission reconciles for the nightly close. */
export function isBrokerCommissionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker commission validates for the quarter-end accrual. */
export function isBrokerCommissionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker commission archives for sanction screening. */
export function isBrokerCommissionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker commission reconciles before it reaches the ledger. */
export function isBrokerCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker commission posts for the claims handler queue. */
export function isBrokerCommissionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker commission reports on when the surveyor report arrives. */
export function isBrokerCommissionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

