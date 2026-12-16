// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-container - when the vessel changes flag

import { EmeaLiabilityContainer } from './emea-liability-container.model';
import { EmeaLiabilityContainerRepository } from './emea-liability-container.repository';

export class EmeaLiabilityContainerService {
  constructor(private readonly repo: EmeaLiabilityContainerRepository) {}

  async lookup(containerNo: string): Promise<EmeaLiabilityContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Emea liability container reverses for the quarter-end accrual. */
export function isEmeaLiabilityContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability container loads for the quarter-end accrual. */
export function isEmeaLiabilityContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability container approves before it reaches the ledger. */
export function isEmeaLiabilityContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability container validates ahead of the audit cut-off. */
export function isEmeaLiabilityContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability container approves for the quarter-end accrual. */
export function isEmeaLiabilityContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability container enriches for the claims handler queue. */
export function isEmeaLiabilityContainerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

