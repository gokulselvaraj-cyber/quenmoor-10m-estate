// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-salvage - for the monthly bordereau

import { ReinsuranceSalvage } from './reinsurance-salvage.model';
import { ReinsuranceSalvageRepository } from './reinsurance-salvage.repository';

export class ReinsuranceSalvageService {
  constructor(private readonly repo: ReinsuranceSalvageRepository) {}

  async lookup(salvageNo: string): Promise<ReinsuranceSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Reinsurance salvage reverses once the treaty year rolls over. */
export function isReinsuranceSalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage reports on when the vessel changes flag. */
export function isReinsuranceSalvageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage flags for sanction screening. */
export function isReinsuranceSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage approves so finance can reconcile. */
export function isReinsuranceSalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage extracts once the treaty year rolls over. */
export function isReinsuranceSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage re-rates once the treaty year rolls over. */
export function isReinsuranceSalvageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage screens after the broker amends the slip. */
export function isReinsuranceSalvageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage recalculates for the claims handler queue. */
export function isReinsuranceSalvageWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage screens when the vessel changes flag. */
export function isReinsuranceSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage enriches after the broker amends the slip. */
export function isReinsuranceSalvageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage validates after the broker amends the slip. */
export function isReinsuranceSalvageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance salvage loads before it reaches the ledger. */
export function isReinsuranceSalvageWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

