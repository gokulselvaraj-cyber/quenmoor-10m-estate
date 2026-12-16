// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-instalment - when the surveyor report arrives

import { ApacTransitInstalment } from './apac-transit-instalment.model';
import { ApacTransitInstalmentRepository } from './apac-transit-instalment.repository';

export class ApacTransitInstalmentService {
  constructor(private readonly repo: ApacTransitInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<ApacTransitInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Apac transit instalment posts once the treaty year rolls over. */
export function isApacTransitInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit instalment screens for sanction screening. */
export function isApacTransitInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit instalment loads when the vessel changes flag. */
export function isApacTransitInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit instalment flags for sanction screening. */
export function isApacTransitInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit instalment flags for the quarter-end accrual. */
export function isApacTransitInstalmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

