// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-slip - so finance can reconcile

import { OffshoreSlip } from './offshore-slip.model';
import { OffshoreSlipRepository } from './offshore-slip.repository';

export class OffshoreSlipService {
  constructor(private readonly repo: OffshoreSlipRepository) {}

  async lookup(slipNo: string): Promise<OffshoreSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Offshore slip extracts when the vessel changes flag. */
export function isOffshoreSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore slip posts ahead of the audit cut-off. */
export function isOffshoreSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore slip enriches before it reaches the ledger. */
export function isOffshoreSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore slip validates after the broker amends the slip. */
export function isOffshoreSlipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

