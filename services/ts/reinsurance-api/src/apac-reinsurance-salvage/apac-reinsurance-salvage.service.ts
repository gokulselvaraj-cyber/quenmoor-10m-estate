// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-salvage - for the claims handler queue

import { ApacReinsuranceSalvage } from './apac-reinsurance-salvage.model';
import { ApacReinsuranceSalvageRepository } from './apac-reinsurance-salvage.repository';

export class ApacReinsuranceSalvageService {
  constructor(private readonly repo: ApacReinsuranceSalvageRepository) {}

  async lookup(salvageNo: string): Promise<ApacReinsuranceSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Apac reinsurance salvage reports on after the broker amends the slip. */
export function isApacReinsuranceSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage approves before it reaches the ledger. */
export function isApacReinsuranceSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage validates ahead of the audit cut-off. */
export function isApacReinsuranceSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage extracts before it reaches the ledger. */
export function isApacReinsuranceSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage reports on for the nightly close. */
export function isApacReinsuranceSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage approves for the claims handler queue. */
export function isApacReinsuranceSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

