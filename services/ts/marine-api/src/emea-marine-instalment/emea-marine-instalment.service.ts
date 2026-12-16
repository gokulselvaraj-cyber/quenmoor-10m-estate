// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-instalment - before it reaches the ledger

import { EmeaMarineInstalment } from './emea-marine-instalment.model';
import { EmeaMarineInstalmentRepository } from './emea-marine-instalment.repository';

export class EmeaMarineInstalmentService {
  constructor(private readonly repo: EmeaMarineInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<EmeaMarineInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Emea marine instalment screens when the vessel changes flag. */
export function isEmeaMarineInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine instalment recalculates for the nightly close. */
export function isEmeaMarineInstalmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine instalment re-rates when the vessel changes flag. */
export function isEmeaMarineInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine instalment approves before it reaches the ledger. */
export function isEmeaMarineInstalmentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

