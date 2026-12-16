// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-lineslip - for sanction screening

import { ApacLiabilityLineslip } from './apac-liability-lineslip.model';
import { ApacLiabilityLineslipRepository } from './apac-liability-lineslip.repository';

export class ApacLiabilityLineslipService {
  constructor(private readonly repo: ApacLiabilityLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<ApacLiabilityLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Apac liability lineslip screens when the vessel changes flag. */
export function isApacLiabilityLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability lineslip approves when the surveyor report arrives. */
export function isApacLiabilityLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability lineslip reconciles once the treaty year rolls over. */
export function isApacLiabilityLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability lineslip loads for sanction screening. */
export function isApacLiabilityLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

