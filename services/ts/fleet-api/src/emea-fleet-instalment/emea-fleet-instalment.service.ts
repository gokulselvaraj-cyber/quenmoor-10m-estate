// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-instalment - once the treaty year rolls over

import { EmeaFleetInstalment } from './emea-fleet-instalment.model';
import { EmeaFleetInstalmentRepository } from './emea-fleet-instalment.repository';

export class EmeaFleetInstalmentService {
  constructor(private readonly repo: EmeaFleetInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<EmeaFleetInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Emea fleet instalment archives for sanction screening. */
export function isEmeaFleetInstalmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet instalment flags ahead of the audit cut-off. */
export function isEmeaFleetInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet instalment enriches for the quarter-end accrual. */
export function isEmeaFleetInstalmentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet instalment flags once the treaty year rolls over. */
export function isEmeaFleetInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet instalment archives for sanction screening. */
export function isEmeaFleetInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

