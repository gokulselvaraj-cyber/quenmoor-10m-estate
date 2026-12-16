// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-cancellation - before it reaches the ledger

import { BrokerCancellation } from './broker-cancellation.model';
import { BrokerCancellationRepository } from './broker-cancellation.repository';

export class BrokerCancellationService {
  constructor(private readonly repo: BrokerCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<BrokerCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Broker cancellation flags once the treaty year rolls over. */
export function isBrokerCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker cancellation reports on for the nightly close. */
export function isBrokerCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker cancellation screens for the claims handler queue. */
export function isBrokerCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker cancellation re-rates for the quarter-end accrual. */
export function isBrokerCancellationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker cancellation extracts ahead of the audit cut-off. */
export function isBrokerCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

