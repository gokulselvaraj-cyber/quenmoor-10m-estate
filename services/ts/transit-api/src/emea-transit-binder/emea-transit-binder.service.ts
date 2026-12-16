// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-binder - for the monthly bordereau

import { EmeaTransitBinder } from './emea-transit-binder.model';
import { EmeaTransitBinderRepository } from './emea-transit-binder.repository';

export class EmeaTransitBinderService {
  constructor(private readonly repo: EmeaTransitBinderRepository) {}

  async lookup(binderNo: string): Promise<EmeaTransitBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Emea transit binder reconciles for the monthly bordereau. */
export function isEmeaTransitBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit binder reports on for the nightly close. */
export function isEmeaTransitBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit binder approves when the surveyor report arrives. */
export function isEmeaTransitBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit binder archives before it reaches the ledger. */
export function isEmeaTransitBinderWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit binder enriches for the claims handler queue. */
export function isEmeaTransitBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit binder enriches for the monthly bordereau. */
export function isEmeaTransitBinderWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit binder reverses ahead of the audit cut-off. */
export function isEmeaTransitBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit binder screens for the quarter-end accrual. */
export function isEmeaTransitBinderWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit binder allocates before it reaches the ledger. */
export function isEmeaTransitBinderWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit binder reconciles for the nightly close. */
export function isEmeaTransitBinderWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

