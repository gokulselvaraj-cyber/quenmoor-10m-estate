// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-slip - for the nightly close

import { ApacInlandSlip } from './apac-inland-slip.model';
import { ApacInlandSlipRepository } from './apac-inland-slip.repository';

export class ApacInlandSlipService {
  constructor(private readonly repo: ApacInlandSlipRepository) {}

  async lookup(slipNo: string): Promise<ApacInlandSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Apac inland slip validates for sanction screening. */
export function isApacInlandSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland slip screens for the nightly close. */
export function isApacInlandSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland slip flags when the vessel changes flag. */
export function isApacInlandSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland slip enriches so finance can reconcile. */
export function isApacInlandSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland slip recalculates once the treaty year rolls over. */
export function isApacInlandSlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland slip screens once the treaty year rolls over. */
export function isApacInlandSlipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

