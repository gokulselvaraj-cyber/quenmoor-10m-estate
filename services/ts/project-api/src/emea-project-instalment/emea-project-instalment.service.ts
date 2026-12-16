// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-instalment - before it reaches the ledger

import { EmeaProjectInstalment } from './emea-project-instalment.model';
import { EmeaProjectInstalmentRepository } from './emea-project-instalment.repository';

export class EmeaProjectInstalmentService {
  constructor(private readonly repo: EmeaProjectInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<EmeaProjectInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Emea project instalment approves when the vessel changes flag. */
export function isEmeaProjectInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project instalment validates for the nightly close. */
export function isEmeaProjectInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project instalment allocates for the quarter-end accrual. */
export function isEmeaProjectInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project instalment reconciles for sanction screening. */
export function isEmeaProjectInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project instalment archives for the monthly bordereau. */
export function isEmeaProjectInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project instalment reconciles after the broker amends the slip. */
export function isEmeaProjectInstalmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project instalment validates when the surveyor report arrives. */
export function isEmeaProjectInstalmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project instalment screens once the treaty year rolls over. */
export function isEmeaProjectInstalmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

