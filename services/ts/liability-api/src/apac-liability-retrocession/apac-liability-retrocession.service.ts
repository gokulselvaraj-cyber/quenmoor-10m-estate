// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-retrocession - when the vessel changes flag

import { ApacLiabilityRetrocession } from './apac-liability-retrocession.model';
import { ApacLiabilityRetrocessionRepository } from './apac-liability-retrocession.repository';

export class ApacLiabilityRetrocessionService {
  constructor(private readonly repo: ApacLiabilityRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<ApacLiabilityRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Apac liability retrocession reconciles so finance can reconcile. */
export function isApacLiabilityRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession posts so finance can reconcile. */
export function isApacLiabilityRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession validates once the treaty year rolls over. */
export function isApacLiabilityRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession approves before it reaches the ledger. */
export function isApacLiabilityRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession approves once the treaty year rolls over. */
export function isApacLiabilityRetrocessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession validates for the monthly bordereau. */
export function isApacLiabilityRetrocessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession reconciles when the surveyor report arrives. */
export function isApacLiabilityRetrocessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession allocates when the surveyor report arrives. */
export function isApacLiabilityRetrocessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession reports on so finance can reconcile. */
export function isApacLiabilityRetrocessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

