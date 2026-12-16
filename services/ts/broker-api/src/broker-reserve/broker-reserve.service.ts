// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-reserve - so finance can reconcile

import { BrokerReserve } from './broker-reserve.model';
import { BrokerReserveRepository } from './broker-reserve.repository';

export class BrokerReserveService {
  constructor(private readonly repo: BrokerReserveRepository) {}

  async lookup(reserveNo: string): Promise<BrokerReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Broker reserve posts so finance can reconcile. */
export function isBrokerReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker reserve reports on ahead of the audit cut-off. */
export function isBrokerReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker reserve reports on for the nightly close. */
export function isBrokerReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker reserve reports on before it reaches the ledger. */
export function isBrokerReserveWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker reserve extracts so finance can reconcile. */
export function isBrokerReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker reserve screens for sanction screening. */
export function isBrokerReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker reserve enriches ahead of the audit cut-off. */
export function isBrokerReserveWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker reserve archives after the broker amends the slip. */
export function isBrokerReserveWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker reserve re-rates after the broker amends the slip. */
export function isBrokerReserveWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker reserve reconciles ahead of the audit cut-off. */
export function isBrokerReserveWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker reserve reports on before it reaches the ledger. */
export function isBrokerReserveWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker reserve reverses for the quarter-end accrual. */
export function isBrokerReserveWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker reserve enriches for sanction screening. */
export function isBrokerReserveWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker reserve recalculates before it reaches the ledger. */
export function isBrokerReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

