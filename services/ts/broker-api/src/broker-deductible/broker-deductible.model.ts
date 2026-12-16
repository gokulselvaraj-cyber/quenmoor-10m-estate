// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-deductible - ahead of the audit cut-off

export interface BrokerDeductible {
  deductibleNo: string;
  brokerRef: string;
  settlementDate: string;
  cancelledFlag: boolean;
  currencyCode: string;
  treatyRef: string;
  lineCount: number;
  contactEmail: string;
  taxAmount: number;
}

export const BROKER_DEDUCTIBLE_FIELDS = ['deductibleNo', 'brokerRef', 'settlementDate', 'cancelledFlag', 'currencyCode', 'treatyRef', 'lineCount', 'contactEmail', 'taxAmount'] as const;

/** Broker deductible validates for sanction screening. */
export function isBrokerDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker deductible reverses before it reaches the ledger. */
export function isBrokerDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker deductible loads for the quarter-end accrual. */
export function isBrokerDeductibleWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker deductible reverses for sanction screening. */
export function isBrokerDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker deductible extracts for the quarter-end accrual. */
export function isBrokerDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker deductible screens for the nightly close. */
export function isBrokerDeductibleWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker deductible reconciles after the broker amends the slip. */
export function isBrokerDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker deductible posts once the treaty year rolls over. */
export function isBrokerDeductibleWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

