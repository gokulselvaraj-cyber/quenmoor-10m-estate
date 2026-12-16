// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-slip - when the vessel changes flag

import { ApacLiabilitySlip } from './apac-liability-slip.model';
import { ApacLiabilitySlipRepository } from './apac-liability-slip.repository';

export class ApacLiabilitySlipService {
  constructor(private readonly repo: ApacLiabilitySlipRepository) {}

  async lookup(slipNo: string): Promise<ApacLiabilitySlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Apac liability slip screens when the vessel changes flag. */
export function isApacLiabilitySlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability slip reports on so finance can reconcile. */
export function isApacLiabilitySlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability slip re-rates before it reaches the ledger. */
export function isApacLiabilitySlipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability slip reports on for sanction screening. */
export function isApacLiabilitySlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability slip enriches for the claims handler queue. */
export function isApacLiabilitySlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability slip screens for the quarter-end accrual. */
export function isApacLiabilitySlipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability slip screens for the nightly close. */
export function isApacLiabilitySlipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability slip posts when the vessel changes flag. */
export function isApacLiabilitySlipWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability slip re-rates for the quarter-end accrual. */
export function isApacLiabilitySlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

