// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-peril - ahead of the audit cut-off

import { ApacProjectPeril } from './apac-project-peril.model';
import { ApacProjectPerilRepository } from './apac-project-peril.repository';

export class ApacProjectPerilService {
  constructor(private readonly repo: ApacProjectPerilRepository) {}

  async lookup(perilNo: string): Promise<ApacProjectPeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Apac project peril screens ahead of the audit cut-off. */
export function isApacProjectPerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project peril re-rates when the surveyor report arrives. */
export function isApacProjectPerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project peril flags once the treaty year rolls over. */
export function isApacProjectPerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project peril extracts so finance can reconcile. */
export function isApacProjectPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project peril re-rates before it reaches the ledger. */
export function isApacProjectPerilWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project peril enriches for the claims handler queue. */
export function isApacProjectPerilWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

