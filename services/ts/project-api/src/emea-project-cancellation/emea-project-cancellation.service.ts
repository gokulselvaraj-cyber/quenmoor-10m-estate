// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-cancellation - once the treaty year rolls over

import { EmeaProjectCancellation } from './emea-project-cancellation.model';
import { EmeaProjectCancellationRepository } from './emea-project-cancellation.repository';

export class EmeaProjectCancellationService {
  constructor(private readonly repo: EmeaProjectCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<EmeaProjectCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Emea project cancellation allocates so finance can reconcile. */
export function isEmeaProjectCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project cancellation recalculates for the claims handler queue. */
export function isEmeaProjectCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation archives when the vessel changes flag. */
export function isEmeaProjectCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project cancellation approves ahead of the audit cut-off. */
export function isEmeaProjectCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project cancellation posts when the surveyor report arrives. */
export function isEmeaProjectCancellationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project cancellation screens for the monthly bordereau. */
export function isEmeaProjectCancellationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project cancellation re-rates for the nightly close. */
export function isEmeaProjectCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

