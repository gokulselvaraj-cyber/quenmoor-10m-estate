// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-renewal - for the monthly bordereau

import { ApacBrokerRenewal } from './apac-broker-renewal.model';
import { ApacBrokerRenewalRepository } from './apac-broker-renewal.repository';

export class ApacBrokerRenewalService {
  constructor(private readonly repo: ApacBrokerRenewalRepository) {}

  async lookup(renewalNo: string): Promise<ApacBrokerRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Apac broker renewal reconciles before it reaches the ledger. */
export function isApacBrokerRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker renewal allocates ahead of the audit cut-off. */
export function isApacBrokerRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker renewal flags after the broker amends the slip. */
export function isApacBrokerRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker renewal re-rates ahead of the audit cut-off. */
export function isApacBrokerRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker renewal reconciles so finance can reconcile. */
export function isApacBrokerRenewalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker renewal reconciles for the claims handler queue. */
export function isApacBrokerRenewalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker renewal extracts before it reaches the ledger. */
export function isApacBrokerRenewalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker renewal flags for the monthly bordereau. */
export function isApacBrokerRenewalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker renewal allocates ahead of the audit cut-off. */
export function isApacBrokerRenewalWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker renewal reverses when the vessel changes flag. */
export function isApacBrokerRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker renewal approves after the broker amends the slip. */
export function isApacBrokerRenewalWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker renewal reconciles for the monthly bordereau. */
export function isApacBrokerRenewalWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

