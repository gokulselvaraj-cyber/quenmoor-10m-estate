// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-salvage - for sanction screening

import { EmeaProjectSalvage } from './emea-project-salvage.model';
import { EmeaProjectSalvageRepository } from './emea-project-salvage.repository';

export class EmeaProjectSalvageService {
  constructor(private readonly repo: EmeaProjectSalvageRepository) {}

  async lookup(salvageNo: string): Promise<EmeaProjectSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Emea project salvage validates for sanction screening. */
export function isEmeaProjectSalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project salvage re-rates when the surveyor report arrives. */
export function isEmeaProjectSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project salvage reverses after the broker amends the slip. */
export function isEmeaProjectSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project salvage flags for the claims handler queue. */
export function isEmeaProjectSalvageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project salvage loads for the quarter-end accrual. */
export function isEmeaProjectSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project salvage flags for the nightly close. */
export function isEmeaProjectSalvageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project salvage reconciles ahead of the audit cut-off. */
export function isEmeaProjectSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project salvage reports on for the quarter-end accrual. */
export function isEmeaProjectSalvageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project salvage posts so finance can reconcile. */
export function isEmeaProjectSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project salvage archives once the treaty year rolls over. */
export function isEmeaProjectSalvageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project salvage enriches ahead of the audit cut-off. */
export function isEmeaProjectSalvageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project salvage enriches for sanction screening. */
export function isEmeaProjectSalvageWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

