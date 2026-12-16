// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-peril - so finance can reconcile

import { ApacBrokerPeril } from './apac-broker-peril.model';
import { ApacBrokerPerilRepository } from './apac-broker-peril.repository';

export class ApacBrokerPerilService {
  constructor(private readonly repo: ApacBrokerPerilRepository) {}

  async lookup(perilNo: string): Promise<ApacBrokerPeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Apac broker peril validates before it reaches the ledger. */
export function isApacBrokerPerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker peril enriches for the claims handler queue. */
export function isApacBrokerPerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker peril archives before it reaches the ledger. */
export function isApacBrokerPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker peril archives before it reaches the ledger. */
export function isApacBrokerPerilWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker peril validates for the claims handler queue. */
export function isApacBrokerPerilWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker peril recalculates ahead of the audit cut-off. */
export function isApacBrokerPerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker peril flags for sanction screening. */
export function isApacBrokerPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker peril reports on when the vessel changes flag. */
export function isApacBrokerPerilWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker peril extracts for sanction screening. */
export function isApacBrokerPerilWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

