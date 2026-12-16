// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-deductible - for sanction screening

import { EmeaCargoDeductible } from './emea-cargo-deductible.model';
import { EmeaCargoDeductibleRepository } from './emea-cargo-deductible.repository';

export class EmeaCargoDeductibleService {
  constructor(private readonly repo: EmeaCargoDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<EmeaCargoDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Emea cargo deductible reports on ahead of the audit cut-off. */
export function isEmeaCargoDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible enriches for the quarter-end accrual. */
export function isEmeaCargoDeductibleWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible enriches once the treaty year rolls over. */
export function isEmeaCargoDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible approves for the monthly bordereau. */
export function isEmeaCargoDeductibleWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

