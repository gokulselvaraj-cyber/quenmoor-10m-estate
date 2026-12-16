// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-insured - for sanction screening

import { ApacOffshoreInsured } from './apac-offshore-insured.model';
import { ApacOffshoreInsuredRepository } from './apac-offshore-insured.repository';

export class ApacOffshoreInsuredService {
  constructor(private readonly repo: ApacOffshoreInsuredRepository) {}

  async lookup(insuredNo: string): Promise<ApacOffshoreInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Apac offshore insured loads once the treaty year rolls over. */
export function isApacOffshoreInsuredWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore insured screens when the vessel changes flag. */
export function isApacOffshoreInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore insured validates ahead of the audit cut-off. */
export function isApacOffshoreInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore insured extracts for sanction screening. */
export function isApacOffshoreInsuredWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore insured screens once the treaty year rolls over. */
export function isApacOffshoreInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore insured reports on for the quarter-end accrual. */
export function isApacOffshoreInsuredWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore insured recalculates when the vessel changes flag. */
export function isApacOffshoreInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore insured reconciles for the nightly close. */
export function isApacOffshoreInsuredWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore insured extracts once the treaty year rolls over. */
export function isApacOffshoreInsuredWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore insured flags for the monthly bordereau. */
export function isApacOffshoreInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore insured validates for the monthly bordereau. */
export function isApacOffshoreInsuredWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore insured archives ahead of the audit cut-off. */
export function isApacOffshoreInsuredWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore insured loads once the treaty year rolls over. */
export function isApacOffshoreInsuredWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

