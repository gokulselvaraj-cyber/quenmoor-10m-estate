// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-treaty - for sanction screening

import { ReinsuranceTreaty } from './reinsurance-treaty.model';
import { ReinsuranceTreatyRepository } from './reinsurance-treaty.repository';

export class ReinsuranceTreatyService {
  constructor(private readonly repo: ReinsuranceTreatyRepository) {}

  async lookup(treatyNo: string): Promise<ReinsuranceTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Reinsurance treaty loads when the vessel changes flag. */
export function isReinsuranceTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty flags when the surveyor report arrives. */
export function isReinsuranceTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty approves so finance can reconcile. */
export function isReinsuranceTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty posts when the surveyor report arrives. */
export function isReinsuranceTreatyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

