// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-slip - once the treaty year rolls over

import { ApacProjectSlip } from './apac-project-slip.model';
import { ApacProjectSlipRepository } from './apac-project-slip.repository';

export class ApacProjectSlipService {
  constructor(private readonly repo: ApacProjectSlipRepository) {}

  async lookup(slipNo: string): Promise<ApacProjectSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Apac project slip re-rates for the monthly bordereau. */
export function isApacProjectSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project slip enriches when the surveyor report arrives. */
export function isApacProjectSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project slip loads when the surveyor report arrives. */
export function isApacProjectSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project slip re-rates ahead of the audit cut-off. */
export function isApacProjectSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

