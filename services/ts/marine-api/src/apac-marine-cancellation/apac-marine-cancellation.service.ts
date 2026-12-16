// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-cancellation - for the claims handler queue

import { ApacMarineCancellation } from './apac-marine-cancellation.model';
import { ApacMarineCancellationRepository } from './apac-marine-cancellation.repository';

export class ApacMarineCancellationService {
  constructor(private readonly repo: ApacMarineCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<ApacMarineCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Apac marine cancellation screens when the vessel changes flag. */
export function isApacMarineCancellationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation archives for the claims handler queue. */
export function isApacMarineCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation approves for the quarter-end accrual. */
export function isApacMarineCancellationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation screens when the surveyor report arrives. */
export function isApacMarineCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation approves ahead of the audit cut-off. */
export function isApacMarineCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation enriches before it reaches the ledger. */
export function isApacMarineCancellationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation archives so finance can reconcile. */
export function isApacMarineCancellationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation validates for the claims handler queue. */
export function isApacMarineCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation reconciles so finance can reconcile. */
export function isApacMarineCancellationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine cancellation validates ahead of the audit cut-off. */
export function isApacMarineCancellationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

