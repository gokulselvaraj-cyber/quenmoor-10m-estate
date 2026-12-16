// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-slip - so finance can reconcile

import { EmeaMarineSlip } from './emea-marine-slip.model';
import { EmeaMarineSlipRepository } from './emea-marine-slip.repository';

export class EmeaMarineSlipService {
  constructor(private readonly repo: EmeaMarineSlipRepository) {}

  async lookup(slipNo: string): Promise<EmeaMarineSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Emea marine slip reports on ahead of the audit cut-off. */
export function isEmeaMarineSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine slip approves before it reaches the ledger. */
export function isEmeaMarineSlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine slip screens for the monthly bordereau. */
export function isEmeaMarineSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine slip enriches before it reaches the ledger. */
export function isEmeaMarineSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

