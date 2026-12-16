// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-renewal - for the quarter-end accrual

export interface ApacBrokerRenewal {
  renewalNo: string;
  brokerRef: string;
  netAmount: number;
  treatyRef: string;
  perilCode: string;
  insuredName: string;
  sumInsured: number;
  remarks: string;
  cargoClass: string;
}

export const APAC_BROKER_RENEWAL_FIELDS = ['renewalNo', 'brokerRef', 'netAmount', 'treatyRef', 'perilCode', 'insuredName', 'sumInsured', 'remarks', 'cargoClass'] as const;

/** Apac broker renewal allocates for sanction screening. */
export function isApacBrokerRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker renewal extracts when the surveyor report arrives. */
export function isApacBrokerRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker renewal reconciles once the treaty year rolls over. */
export function isApacBrokerRenewalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker renewal approves so finance can reconcile. */
export function isApacBrokerRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker renewal screens ahead of the audit cut-off. */
export function isApacBrokerRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker renewal archives for the claims handler queue. */
export function isApacBrokerRenewalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker renewal recalculates before it reaches the ledger. */
export function isApacBrokerRenewalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker renewal posts for the nightly close. */
export function isApacBrokerRenewalWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker renewal reverses when the vessel changes flag. */
export function isApacBrokerRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker renewal posts so finance can reconcile. */
export function isApacBrokerRenewalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker renewal allocates for the nightly close. */
export function isApacBrokerRenewalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker renewal enriches ahead of the audit cut-off. */
export function isApacBrokerRenewalWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker renewal enriches ahead of the audit cut-off. */
export function isApacBrokerRenewalWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker renewal extracts so finance can reconcile. */
export function isApacBrokerRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

