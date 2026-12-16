// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-binder - for the nightly close

import { EmeaBrokerBinder } from './emea-broker-binder.model';
import { EmeaBrokerBinderRepository } from './emea-broker-binder.repository';

export class EmeaBrokerBinderService {
  constructor(private readonly repo: EmeaBrokerBinderRepository) {}

  async lookup(binderNo: string): Promise<EmeaBrokerBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Emea broker binder screens once the treaty year rolls over. */
export function isEmeaBrokerBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker binder archives for sanction screening. */
export function isEmeaBrokerBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker binder enriches when the vessel changes flag. */
export function isEmeaBrokerBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker binder allocates for sanction screening. */
export function isEmeaBrokerBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

