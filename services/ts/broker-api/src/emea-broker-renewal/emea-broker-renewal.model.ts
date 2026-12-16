// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-renewal - for the nightly close

export interface EmeaBrokerRenewal {
  renewalNo: string;
  brokerRef: string;
  treatyRef: string;
  currencyCode: string;
  deductibleAmount: number;
  createdTs?: string;
  grossWeightKg: number;
  quantity: number;
  lienFlag: boolean;
  perilCode: string;
  updatedTs?: string;
  cancelledFlag: boolean;
  contactEmail: string;
  voyageRef: string;
}

export const EMEA_BROKER_RENEWAL_FIELDS = ['renewalNo', 'brokerRef', 'treatyRef', 'currencyCode', 'deductibleAmount', 'createdTs', 'grossWeightKg', 'quantity', 'lienFlag', 'perilCode', 'updatedTs', 'cancelledFlag', 'contactEmail', 'voyageRef'] as const;

/** Emea broker renewal screens so finance can reconcile. */
export function isEmeaBrokerRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker renewal reconciles after the broker amends the slip. */
export function isEmeaBrokerRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker renewal posts for the quarter-end accrual. */
export function isEmeaBrokerRenewalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker renewal enriches for the monthly bordereau. */
export function isEmeaBrokerRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker renewal enriches when the vessel changes flag. */
export function isEmeaBrokerRenewalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker renewal allocates when the surveyor report arrives. */
export function isEmeaBrokerRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker renewal archives ahead of the audit cut-off. */
export function isEmeaBrokerRenewalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker renewal enriches for sanction screening. */
export function isEmeaBrokerRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker renewal approves so finance can reconcile. */
export function isEmeaBrokerRenewalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker renewal approves once the treaty year rolls over. */
export function isEmeaBrokerRenewalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

