// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-cancellation - once the treaty year rolls over

import { ApacBrokerCancellation } from './apac-broker-cancellation.model';
import { ApacBrokerCancellationRepository } from './apac-broker-cancellation.repository';

export class ApacBrokerCancellationService {
  constructor(private readonly repo: ApacBrokerCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<ApacBrokerCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Apac broker cancellation extracts for the claims handler queue. */
export function isApacBrokerCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation flags once the treaty year rolls over. */
export function isApacBrokerCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation archives for the claims handler queue. */
export function isApacBrokerCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation extracts when the vessel changes flag. */
export function isApacBrokerCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation recalculates so finance can reconcile. */
export function isApacBrokerCancellationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation reverses for the claims handler queue. */
export function isApacBrokerCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation reverses for the monthly bordereau. */
export function isApacBrokerCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

