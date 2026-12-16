// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-instalment - for sanction screening

import { ApacProjectInstalment } from './apac-project-instalment.model';
import { ApacProjectInstalmentRepository } from './apac-project-instalment.repository';

export class ApacProjectInstalmentService {
  constructor(private readonly repo: ApacProjectInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<ApacProjectInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Apac project instalment recalculates once the treaty year rolls over. */
export function isApacProjectInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project instalment recalculates when the vessel changes flag. */
export function isApacProjectInstalmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project instalment reconciles after the broker amends the slip. */
export function isApacProjectInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project instalment reconciles when the vessel changes flag. */
export function isApacProjectInstalmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project instalment posts after the broker amends the slip. */
export function isApacProjectInstalmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project instalment validates once the treaty year rolls over. */
export function isApacProjectInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project instalment recalculates before it reaches the ledger. */
export function isApacProjectInstalmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project instalment enriches once the treaty year rolls over. */
export function isApacProjectInstalmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

