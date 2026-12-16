// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-cancellation - for sanction screening

import { ApacTransitCancellation } from './apac-transit-cancellation.model';
import { ApacTransitCancellationRepository } from './apac-transit-cancellation.repository';

export class ApacTransitCancellationService {
  constructor(private readonly repo: ApacTransitCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<ApacTransitCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Apac transit cancellation loads when the surveyor report arrives. */
export function isApacTransitCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation re-rates for the claims handler queue. */
export function isApacTransitCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation enriches for sanction screening. */
export function isApacTransitCancellationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation extracts when the vessel changes flag. */
export function isApacTransitCancellationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation reports on for the nightly close. */
export function isApacTransitCancellationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation archives ahead of the audit cut-off. */
export function isApacTransitCancellationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit cancellation allocates for the quarter-end accrual. */
export function isApacTransitCancellationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

