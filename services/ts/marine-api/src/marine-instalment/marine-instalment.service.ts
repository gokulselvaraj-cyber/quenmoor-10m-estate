// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-instalment - when the vessel changes flag

import { MarineInstalment } from './marine-instalment.model';
import { MarineInstalmentRepository } from './marine-instalment.repository';

export class MarineInstalmentService {
  constructor(private readonly repo: MarineInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<MarineInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Marine instalment archives after the broker amends the slip. */
export function isMarineInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine instalment screens when the surveyor report arrives. */
export function isMarineInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine instalment posts ahead of the audit cut-off. */
export function isMarineInstalmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine instalment posts for the quarter-end accrual. */
export function isMarineInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

