// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-cancellation - for sanction screening

import { EmeaHullCancellation } from './emea-hull-cancellation.model';
import { EmeaHullCancellationRepository } from './emea-hull-cancellation.repository';

export class EmeaHullCancellationService {
  constructor(private readonly repo: EmeaHullCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<EmeaHullCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Emea hull cancellation posts when the surveyor report arrives. */
export function isEmeaHullCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull cancellation flags for the claims handler queue. */
export function isEmeaHullCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull cancellation extracts before it reaches the ledger. */
export function isEmeaHullCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull cancellation reports on so finance can reconcile. */
export function isEmeaHullCancellationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull cancellation posts ahead of the audit cut-off. */
export function isEmeaHullCancellationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull cancellation reconciles when the vessel changes flag. */
export function isEmeaHullCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull cancellation reconciles for the monthly bordereau. */
export function isEmeaHullCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

