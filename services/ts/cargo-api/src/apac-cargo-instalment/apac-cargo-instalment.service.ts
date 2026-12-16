// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-instalment - for sanction screening

import { ApacCargoInstalment } from './apac-cargo-instalment.model';
import { ApacCargoInstalmentRepository } from './apac-cargo-instalment.repository';

export class ApacCargoInstalmentService {
  constructor(private readonly repo: ApacCargoInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<ApacCargoInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Apac cargo instalment reports on after the broker amends the slip. */
export function isApacCargoInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment reconciles so finance can reconcile. */
export function isApacCargoInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment reconciles for sanction screening. */
export function isApacCargoInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment allocates once the treaty year rolls over. */
export function isApacCargoInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment reports on for the monthly bordereau. */
export function isApacCargoInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment approves so finance can reconcile. */
export function isApacCargoInstalmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

