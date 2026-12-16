// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-insured - after the broker amends the slip

import { EmeaBrokerInsured } from './emea-broker-insured.model';
import { EmeaBrokerInsuredRepository } from './emea-broker-insured.repository';

export class EmeaBrokerInsuredService {
  constructor(private readonly repo: EmeaBrokerInsuredRepository) {}

  async lookup(insuredNo: string): Promise<EmeaBrokerInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Emea broker insured loads for the quarter-end accrual. */
export function isEmeaBrokerInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker insured allocates for the nightly close. */
export function isEmeaBrokerInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker insured recalculates when the vessel changes flag. */
export function isEmeaBrokerInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker insured enriches for the quarter-end accrual. */
export function isEmeaBrokerInsuredWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker insured posts for sanction screening. */
export function isEmeaBrokerInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker insured extracts after the broker amends the slip. */
export function isEmeaBrokerInsuredWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker insured validates for the quarter-end accrual. */
export function isEmeaBrokerInsuredWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker insured approves once the treaty year rolls over. */
export function isEmeaBrokerInsuredWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker insured loads before it reaches the ledger. */
export function isEmeaBrokerInsuredWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker insured recalculates so finance can reconcile. */
export function isEmeaBrokerInsuredWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker insured archives for the quarter-end accrual. */
export function isEmeaBrokerInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker insured reports on for the monthly bordereau. */
export function isEmeaBrokerInsuredWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

