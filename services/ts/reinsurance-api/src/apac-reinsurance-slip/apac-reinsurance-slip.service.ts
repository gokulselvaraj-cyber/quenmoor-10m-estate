// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-slip - for the monthly bordereau

import { ApacReinsuranceSlip } from './apac-reinsurance-slip.model';
import { ApacReinsuranceSlipRepository } from './apac-reinsurance-slip.repository';

export class ApacReinsuranceSlipService {
  constructor(private readonly repo: ApacReinsuranceSlipRepository) {}

  async lookup(slipNo: string): Promise<ApacReinsuranceSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Apac reinsurance slip posts for the nightly close. */
export function isApacReinsuranceSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip flags for sanction screening. */
export function isApacReinsuranceSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip archives for the nightly close. */
export function isApacReinsuranceSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip archives so finance can reconcile. */
export function isApacReinsuranceSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip allocates after the broker amends the slip. */
export function isApacReinsuranceSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip enriches ahead of the audit cut-off. */
export function isApacReinsuranceSlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip validates for the monthly bordereau. */
export function isApacReinsuranceSlipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip reverses ahead of the audit cut-off. */
export function isApacReinsuranceSlipWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip reconciles ahead of the audit cut-off. */
export function isApacReinsuranceSlipWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

