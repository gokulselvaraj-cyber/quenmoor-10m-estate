// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-instalment - before it reaches the ledger

import { EmeaInlandInstalment } from './emea-inland-instalment.model';
import { EmeaInlandInstalmentRepository } from './emea-inland-instalment.repository';

export class EmeaInlandInstalmentService {
  constructor(private readonly repo: EmeaInlandInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<EmeaInlandInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Emea inland instalment loads when the surveyor report arrives. */
export function isEmeaInlandInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland instalment allocates for the nightly close. */
export function isEmeaInlandInstalmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland instalment approves for the claims handler queue. */
export function isEmeaInlandInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland instalment re-rates before it reaches the ledger. */
export function isEmeaInlandInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

