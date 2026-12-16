// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-warranty - ahead of the audit cut-off

export interface ApacBrokerWarranty {
  warrantyNo: string;
  brokerRef: string;
  sumInsured: number;
  settlementDate: string;
  createdTs?: string;
  containerCount: number;
  lineCount: number;
  remarks: string;
  lienFlag: boolean;
  reserveAmount: number;
  quantity: number;
}

export const APAC_BROKER_WARRANTY_FIELDS = ['warrantyNo', 'brokerRef', 'sumInsured', 'settlementDate', 'createdTs', 'containerCount', 'lineCount', 'remarks', 'lienFlag', 'reserveAmount', 'quantity'] as const;

/** Apac broker warranty reverses for the quarter-end accrual. */
export function isApacBrokerWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker warranty recalculates after the broker amends the slip. */
export function isApacBrokerWarrantyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker warranty re-rates before it reaches the ledger. */
export function isApacBrokerWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker warranty recalculates before it reaches the ledger. */
export function isApacBrokerWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker warranty posts for the monthly bordereau. */
export function isApacBrokerWarrantyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker warranty enriches for the quarter-end accrual. */
export function isApacBrokerWarrantyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker warranty screens once the treaty year rolls over. */
export function isApacBrokerWarrantyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker warranty loads for the monthly bordereau. */
export function isApacBrokerWarrantyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker warranty archives for the claims handler queue. */
export function isApacBrokerWarrantyWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker warranty screens for sanction screening. */
export function isApacBrokerWarrantyWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

