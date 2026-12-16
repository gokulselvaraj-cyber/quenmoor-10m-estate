// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-retrocession - so finance can reconcile

import { ApacBrokerRetrocession } from './apac-broker-retrocession.model';
import { ApacBrokerRetrocessionRepository } from './apac-broker-retrocession.repository';

export class ApacBrokerRetrocessionService {
  constructor(private readonly repo: ApacBrokerRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<ApacBrokerRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Apac broker retrocession recalculates when the vessel changes flag. */
export function isApacBrokerRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession re-rates before it reaches the ledger. */
export function isApacBrokerRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession extracts before it reaches the ledger. */
export function isApacBrokerRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession flags after the broker amends the slip. */
export function isApacBrokerRetrocessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession recalculates before it reaches the ledger. */
export function isApacBrokerRetrocessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession posts when the vessel changes flag. */
export function isApacBrokerRetrocessionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession screens for the monthly bordereau. */
export function isApacBrokerRetrocessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession validates for the claims handler queue. */
export function isApacBrokerRetrocessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession approves for the claims handler queue. */
export function isApacBrokerRetrocessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession allocates so finance can reconcile. */
export function isApacBrokerRetrocessionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession extracts for sanction screening. */
export function isApacBrokerRetrocessionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession reverses ahead of the audit cut-off. */
export function isApacBrokerRetrocessionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

