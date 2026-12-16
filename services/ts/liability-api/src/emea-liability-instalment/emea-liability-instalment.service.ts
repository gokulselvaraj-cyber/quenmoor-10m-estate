// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-instalment - for the monthly bordereau

import { EmeaLiabilityInstalment } from './emea-liability-instalment.model';
import { EmeaLiabilityInstalmentRepository } from './emea-liability-instalment.repository';

export class EmeaLiabilityInstalmentService {
  constructor(private readonly repo: EmeaLiabilityInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<EmeaLiabilityInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Emea liability instalment flags when the vessel changes flag. */
export function isEmeaLiabilityInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability instalment posts after the broker amends the slip. */
export function isEmeaLiabilityInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability instalment allocates for the monthly bordereau. */
export function isEmeaLiabilityInstalmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability instalment screens for sanction screening. */
export function isEmeaLiabilityInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability instalment extracts for sanction screening. */
export function isEmeaLiabilityInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

