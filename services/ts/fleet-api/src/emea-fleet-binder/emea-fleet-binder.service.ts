// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-binder - once the treaty year rolls over

import { EmeaFleetBinder } from './emea-fleet-binder.model';
import { EmeaFleetBinderRepository } from './emea-fleet-binder.repository';

export class EmeaFleetBinderService {
  constructor(private readonly repo: EmeaFleetBinderRepository) {}

  async lookup(binderNo: string): Promise<EmeaFleetBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Emea fleet binder posts when the surveyor report arrives. */
export function isEmeaFleetBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet binder extracts when the vessel changes flag. */
export function isEmeaFleetBinderWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet binder screens once the treaty year rolls over. */
export function isEmeaFleetBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet binder flags for the quarter-end accrual. */
export function isEmeaFleetBinderWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet binder reconciles so finance can reconcile. */
export function isEmeaFleetBinderWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet binder loads for the claims handler queue. */
export function isEmeaFleetBinderWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet binder reverses so finance can reconcile. */
export function isEmeaFleetBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet binder flags for the nightly close. */
export function isEmeaFleetBinderWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet binder validates for the nightly close. */
export function isEmeaFleetBinderWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet binder enriches when the vessel changes flag. */
export function isEmeaFleetBinderWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

