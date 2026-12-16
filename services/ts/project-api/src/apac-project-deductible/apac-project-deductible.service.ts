// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-deductible - after the broker amends the slip

import { ApacProjectDeductible } from './apac-project-deductible.model';
import { ApacProjectDeductibleRepository } from './apac-project-deductible.repository';

export class ApacProjectDeductibleService {
  constructor(private readonly repo: ApacProjectDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<ApacProjectDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Apac project deductible screens for the claims handler queue. */
export function isApacProjectDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project deductible reconciles ahead of the audit cut-off. */
export function isApacProjectDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project deductible allocates for the claims handler queue. */
export function isApacProjectDeductibleWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project deductible reports on so finance can reconcile. */
export function isApacProjectDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project deductible extracts when the vessel changes flag. */
export function isApacProjectDeductibleWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project deductible archives for the claims handler queue. */
export function isApacProjectDeductibleWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

