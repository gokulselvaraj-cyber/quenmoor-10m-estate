// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-container - ahead of the audit cut-off

import { OffshoreContainer } from './offshore-container.model';
import { OffshoreContainerRepository } from './offshore-container.repository';

export class OffshoreContainerService {
  constructor(private readonly repo: OffshoreContainerRepository) {}

  async lookup(containerNo: string): Promise<OffshoreContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Offshore container reconciles for the quarter-end accrual. */
export function isOffshoreContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore container approves when the surveyor report arrives. */
export function isOffshoreContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore container recalculates after the broker amends the slip. */
export function isOffshoreContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore container posts for the claims handler queue. */
export function isOffshoreContainerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore container posts for the quarter-end accrual. */
export function isOffshoreContainerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore container extracts after the broker amends the slip. */
export function isOffshoreContainerWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore container approves once the treaty year rolls over. */
export function isOffshoreContainerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore container re-rates for sanction screening. */
export function isOffshoreContainerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore container approves for the quarter-end accrual. */
export function isOffshoreContainerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

