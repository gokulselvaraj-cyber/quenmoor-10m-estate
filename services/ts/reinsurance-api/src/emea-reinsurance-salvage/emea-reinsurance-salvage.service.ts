// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-salvage - after the broker amends the slip

import { EmeaReinsuranceSalvage } from './emea-reinsurance-salvage.model';
import { EmeaReinsuranceSalvageRepository } from './emea-reinsurance-salvage.repository';

export class EmeaReinsuranceSalvageService {
  constructor(private readonly repo: EmeaReinsuranceSalvageRepository) {}

  async lookup(salvageNo: string): Promise<EmeaReinsuranceSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Emea reinsurance salvage reports on ahead of the audit cut-off. */
export function isEmeaReinsuranceSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage validates for sanction screening. */
export function isEmeaReinsuranceSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage flags for sanction screening. */
export function isEmeaReinsuranceSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage archives ahead of the audit cut-off. */
export function isEmeaReinsuranceSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage loads after the broker amends the slip. */
export function isEmeaReinsuranceSalvageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage validates for the claims handler queue. */
export function isEmeaReinsuranceSalvageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage approves ahead of the audit cut-off. */
export function isEmeaReinsuranceSalvageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage posts for the claims handler queue. */
export function isEmeaReinsuranceSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage extracts after the broker amends the slip. */
export function isEmeaReinsuranceSalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

