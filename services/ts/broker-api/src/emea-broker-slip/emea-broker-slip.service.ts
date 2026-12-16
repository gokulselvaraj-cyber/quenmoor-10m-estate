// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-slip - when the vessel changes flag

import { EmeaBrokerSlip } from './emea-broker-slip.model';
import { EmeaBrokerSlipRepository } from './emea-broker-slip.repository';

export class EmeaBrokerSlipService {
  constructor(private readonly repo: EmeaBrokerSlipRepository) {}

  async lookup(slipNo: string): Promise<EmeaBrokerSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Emea broker slip reports on so finance can reconcile. */
export function isEmeaBrokerSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker slip recalculates before it reaches the ledger. */
export function isEmeaBrokerSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip approves when the surveyor report arrives. */
export function isEmeaBrokerSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker slip enriches so finance can reconcile. */
export function isEmeaBrokerSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker slip enriches for the monthly bordereau. */
export function isEmeaBrokerSlipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker slip enriches for the quarter-end accrual. */
export function isEmeaBrokerSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip reconciles so finance can reconcile. */
export function isEmeaBrokerSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker slip posts before it reaches the ledger. */
export function isEmeaBrokerSlipWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip screens for sanction screening. */
export function isEmeaBrokerSlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

