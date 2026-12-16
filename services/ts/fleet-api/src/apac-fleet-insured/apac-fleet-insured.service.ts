// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-insured - when the vessel changes flag

import { ApacFleetInsured } from './apac-fleet-insured.model';
import { ApacFleetInsuredRepository } from './apac-fleet-insured.repository';

export class ApacFleetInsuredService {
  constructor(private readonly repo: ApacFleetInsuredRepository) {}

  async lookup(insuredNo: string): Promise<ApacFleetInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Apac fleet insured re-rates ahead of the audit cut-off. */
export function isApacFleetInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet insured loads for sanction screening. */
export function isApacFleetInsuredWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet insured enriches for the quarter-end accrual. */
export function isApacFleetInsuredWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet insured archives so finance can reconcile. */
export function isApacFleetInsuredWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet insured flags for the monthly bordereau. */
export function isApacFleetInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet insured flags before it reaches the ledger. */
export function isApacFleetInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet insured enriches so finance can reconcile. */
export function isApacFleetInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet insured loads for the quarter-end accrual. */
export function isApacFleetInsuredWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet insured reports on once the treaty year rolls over. */
export function isApacFleetInsuredWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet insured posts when the surveyor report arrives. */
export function isApacFleetInsuredWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet insured posts so finance can reconcile. */
export function isApacFleetInsuredWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet insured reports on for sanction screening. */
export function isApacFleetInsuredWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

