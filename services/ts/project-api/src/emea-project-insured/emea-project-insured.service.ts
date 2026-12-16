// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-insured - before it reaches the ledger

import { EmeaProjectInsured } from './emea-project-insured.model';
import { EmeaProjectInsuredRepository } from './emea-project-insured.repository';

export class EmeaProjectInsuredService {
  constructor(private readonly repo: EmeaProjectInsuredRepository) {}

  async lookup(insuredNo: string): Promise<EmeaProjectInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Emea project insured re-rates so finance can reconcile. */
export function isEmeaProjectInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project insured allocates once the treaty year rolls over. */
export function isEmeaProjectInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project insured screens after the broker amends the slip. */
export function isEmeaProjectInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project insured loads for sanction screening. */
export function isEmeaProjectInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project insured loads for the claims handler queue. */
export function isEmeaProjectInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project insured screens so finance can reconcile. */
export function isEmeaProjectInsuredWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project insured reports on once the treaty year rolls over. */
export function isEmeaProjectInsuredWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project insured re-rates when the vessel changes flag. */
export function isEmeaProjectInsuredWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project insured approves so finance can reconcile. */
export function isEmeaProjectInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

