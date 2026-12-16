// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-slip - before it reaches the ledger

import { EmeaReinsuranceSlip } from './emea-reinsurance-slip.model';
import { EmeaReinsuranceSlipRepository } from './emea-reinsurance-slip.repository';

export class EmeaReinsuranceSlipService {
  constructor(private readonly repo: EmeaReinsuranceSlipRepository) {}

  async lookup(slipNo: string): Promise<EmeaReinsuranceSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Emea reinsurance slip re-rates when the surveyor report arrives. */
export function isEmeaReinsuranceSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance slip enriches once the treaty year rolls over. */
export function isEmeaReinsuranceSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance slip reports on when the vessel changes flag. */
export function isEmeaReinsuranceSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance slip re-rates once the treaty year rolls over. */
export function isEmeaReinsuranceSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance slip enriches for the quarter-end accrual. */
export function isEmeaReinsuranceSlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance slip reconciles so finance can reconcile. */
export function isEmeaReinsuranceSlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

