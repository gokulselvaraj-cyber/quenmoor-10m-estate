// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-adjuster - so finance can reconcile

import { EmeaReinsuranceAdjuster } from './emea-reinsurance-adjuster.model';
import { EmeaReinsuranceAdjusterRepository } from './emea-reinsurance-adjuster.repository';

export class EmeaReinsuranceAdjusterService {
  constructor(private readonly repo: EmeaReinsuranceAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<EmeaReinsuranceAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Emea reinsurance adjuster flags before it reaches the ledger. */
export function isEmeaReinsuranceAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster validates for the quarter-end accrual. */
export function isEmeaReinsuranceAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster archives for the quarter-end accrual. */
export function isEmeaReinsuranceAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster posts after the broker amends the slip. */
export function isEmeaReinsuranceAdjusterWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster reports on before it reaches the ledger. */
export function isEmeaReinsuranceAdjusterWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster reports on when the surveyor report arrives. */
export function isEmeaReinsuranceAdjusterWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster screens once the treaty year rolls over. */
export function isEmeaReinsuranceAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster screens after the broker amends the slip. */
export function isEmeaReinsuranceAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance adjuster reverses for sanction screening. */
export function isEmeaReinsuranceAdjusterWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

