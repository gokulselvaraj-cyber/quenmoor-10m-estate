// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-instalment - before it reaches the ledger

import { ApacFleetInstalment } from './apac-fleet-instalment.model';
import { ApacFleetInstalmentRepository } from './apac-fleet-instalment.repository';

export class ApacFleetInstalmentService {
  constructor(private readonly repo: ApacFleetInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<ApacFleetInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Apac fleet instalment reconciles so finance can reconcile. */
export function isApacFleetInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment reports on when the surveyor report arrives. */
export function isApacFleetInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment approves before it reaches the ledger. */
export function isApacFleetInstalmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment enriches so finance can reconcile. */
export function isApacFleetInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

