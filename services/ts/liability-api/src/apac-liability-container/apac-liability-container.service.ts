// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-container - before it reaches the ledger

import { ApacLiabilityContainer } from './apac-liability-container.model';
import { ApacLiabilityContainerRepository } from './apac-liability-container.repository';

export class ApacLiabilityContainerService {
  constructor(private readonly repo: ApacLiabilityContainerRepository) {}

  async lookup(containerNo: string): Promise<ApacLiabilityContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Apac liability container recalculates once the treaty year rolls over. */
export function isApacLiabilityContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability container flags for sanction screening. */
export function isApacLiabilityContainerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability container re-rates so finance can reconcile. */
export function isApacLiabilityContainerWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container allocates ahead of the audit cut-off. */
export function isApacLiabilityContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability container reverses for the claims handler queue. */
export function isApacLiabilityContainerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability container enriches for sanction screening. */
export function isApacLiabilityContainerWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container screens for the quarter-end accrual. */
export function isApacLiabilityContainerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability container loads for the monthly bordereau. */
export function isApacLiabilityContainerWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container extracts when the surveyor report arrives. */
export function isApacLiabilityContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container re-rates when the surveyor report arrives. */
export function isApacLiabilityContainerWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container recalculates after the broker amends the slip. */
export function isApacLiabilityContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability container approves for the quarter-end accrual. */
export function isApacLiabilityContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability container approves once the treaty year rolls over. */
export function isApacLiabilityContainerWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability container extracts ahead of the audit cut-off. */
export function isApacLiabilityContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

