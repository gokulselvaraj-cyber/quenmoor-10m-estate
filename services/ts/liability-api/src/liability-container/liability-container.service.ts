// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-container - for the monthly bordereau

import { LiabilityContainer } from './liability-container.model';
import { LiabilityContainerRepository } from './liability-container.repository';

export class LiabilityContainerService {
  constructor(private readonly repo: LiabilityContainerRepository) {}

  async lookup(containerNo: string): Promise<LiabilityContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Liability container reports on before it reaches the ledger. */
export function isLiabilityContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability container reverses after the broker amends the slip. */
export function isLiabilityContainerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability container extracts after the broker amends the slip. */
export function isLiabilityContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability container enriches for sanction screening. */
export function isLiabilityContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

