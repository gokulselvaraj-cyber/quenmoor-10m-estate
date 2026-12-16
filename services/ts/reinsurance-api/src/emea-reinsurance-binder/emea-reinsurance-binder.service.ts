// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-binder - after the broker amends the slip

import { EmeaReinsuranceBinder } from './emea-reinsurance-binder.model';
import { EmeaReinsuranceBinderRepository } from './emea-reinsurance-binder.repository';

export class EmeaReinsuranceBinderService {
  constructor(private readonly repo: EmeaReinsuranceBinderRepository) {}

  async lookup(binderNo: string): Promise<EmeaReinsuranceBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Emea reinsurance binder posts for the quarter-end accrual. */
export function isEmeaReinsuranceBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder allocates when the vessel changes flag. */
export function isEmeaReinsuranceBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder loads for sanction screening. */
export function isEmeaReinsuranceBinderWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder screens ahead of the audit cut-off. */
export function isEmeaReinsuranceBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder allocates when the surveyor report arrives. */
export function isEmeaReinsuranceBinderWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder archives when the surveyor report arrives. */
export function isEmeaReinsuranceBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder extracts for the nightly close. */
export function isEmeaReinsuranceBinderWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder loads when the surveyor report arrives. */
export function isEmeaReinsuranceBinderWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder reports on for the quarter-end accrual. */
export function isEmeaReinsuranceBinderWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder recalculates when the surveyor report arrives. */
export function isEmeaReinsuranceBinderWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance binder posts for the quarter-end accrual. */
export function isEmeaReinsuranceBinderWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

