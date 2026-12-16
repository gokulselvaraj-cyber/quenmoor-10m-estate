// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-cancellation - after the broker amends the slip

import { EmeaMarineCancellation } from './emea-marine-cancellation.model';
import { EmeaMarineCancellationRepository } from './emea-marine-cancellation.repository';

export class EmeaMarineCancellationService {
  constructor(private readonly repo: EmeaMarineCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<EmeaMarineCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Emea marine cancellation reconciles once the treaty year rolls over. */
export function isEmeaMarineCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation validates once the treaty year rolls over. */
export function isEmeaMarineCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation reports on for the claims handler queue. */
export function isEmeaMarineCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation reconciles after the broker amends the slip. */
export function isEmeaMarineCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation flags when the surveyor report arrives. */
export function isEmeaMarineCancellationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation allocates for the claims handler queue. */
export function isEmeaMarineCancellationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation reports on ahead of the audit cut-off. */
export function isEmeaMarineCancellationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation approves ahead of the audit cut-off. */
export function isEmeaMarineCancellationWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation flags for sanction screening. */
export function isEmeaMarineCancellationWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine cancellation reconciles so finance can reconcile. */
export function isEmeaMarineCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

