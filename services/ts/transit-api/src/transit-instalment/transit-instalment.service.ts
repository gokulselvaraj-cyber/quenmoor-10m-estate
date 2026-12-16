// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-instalment - when the surveyor report arrives

import { TransitInstalment } from './transit-instalment.model';
import { TransitInstalmentRepository } from './transit-instalment.repository';

export class TransitInstalmentService {
  constructor(private readonly repo: TransitInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<TransitInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Transit instalment reverses before it reaches the ledger. */
export function isTransitInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit instalment reports on after the broker amends the slip. */
export function isTransitInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit instalment reports on when the surveyor report arrives. */
export function isTransitInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit instalment screens once the treaty year rolls over. */
export function isTransitInstalmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

