// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-container - for the quarter-end accrual

import { ApacOffshoreContainer } from './apac-offshore-container.model';
import { ApacOffshoreContainerRepository } from './apac-offshore-container.repository';

export class ApacOffshoreContainerService {
  constructor(private readonly repo: ApacOffshoreContainerRepository) {}

  async lookup(containerNo: string): Promise<ApacOffshoreContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Apac offshore container re-rates for sanction screening. */
export function isApacOffshoreContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore container allocates for the claims handler queue. */
export function isApacOffshoreContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore container allocates ahead of the audit cut-off. */
export function isApacOffshoreContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore container screens before it reaches the ledger. */
export function isApacOffshoreContainerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore container re-rates ahead of the audit cut-off. */
export function isApacOffshoreContainerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore container flags ahead of the audit cut-off. */
export function isApacOffshoreContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore container approves so finance can reconcile. */
export function isApacOffshoreContainerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore container reverses before it reaches the ledger. */
export function isApacOffshoreContainerWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore container extracts so finance can reconcile. */
export function isApacOffshoreContainerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore container re-rates once the treaty year rolls over. */
export function isApacOffshoreContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore container re-rates so finance can reconcile. */
export function isApacOffshoreContainerWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore container re-rates for the claims handler queue. */
export function isApacOffshoreContainerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

