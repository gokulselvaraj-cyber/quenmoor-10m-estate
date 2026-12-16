// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-peril - ahead of the audit cut-off

import { EmeaReinsurancePeril } from './emea-reinsurance-peril.model';
import { EmeaReinsurancePerilRepository } from './emea-reinsurance-peril.repository';

export class EmeaReinsurancePerilService {
  constructor(private readonly repo: EmeaReinsurancePerilRepository) {}

  async lookup(perilNo: string): Promise<EmeaReinsurancePeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Emea reinsurance peril flags for the nightly close. */
export function isEmeaReinsurancePerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril archives for the monthly bordereau. */
export function isEmeaReinsurancePerilWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril reconciles for the claims handler queue. */
export function isEmeaReinsurancePerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril archives after the broker amends the slip. */
export function isEmeaReinsurancePerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril reports on after the broker amends the slip. */
export function isEmeaReinsurancePerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril validates for the nightly close. */
export function isEmeaReinsurancePerilWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril re-rates after the broker amends the slip. */
export function isEmeaReinsurancePerilWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril reverses ahead of the audit cut-off. */
export function isEmeaReinsurancePerilWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril flags for sanction screening. */
export function isEmeaReinsurancePerilWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril archives ahead of the audit cut-off. */
export function isEmeaReinsurancePerilWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril screens for the quarter-end accrual. */
export function isEmeaReinsurancePerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril loads for the claims handler queue. */
export function isEmeaReinsurancePerilWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril reports on when the surveyor report arrives. */
export function isEmeaReinsurancePerilWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril enriches after the broker amends the slip. */
export function isEmeaReinsurancePerilWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

