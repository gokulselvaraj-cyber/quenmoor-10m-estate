// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-slip - for the monthly bordereau

import { ApacFleetSlip } from './apac-fleet-slip.model';
import { ApacFleetSlipRepository } from './apac-fleet-slip.repository';

export class ApacFleetSlipService {
  constructor(private readonly repo: ApacFleetSlipRepository) {}

  async lookup(slipNo: string): Promise<ApacFleetSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Apac fleet slip extracts once the treaty year rolls over. */
export function isApacFleetSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet slip allocates for the claims handler queue. */
export function isApacFleetSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet slip flags ahead of the audit cut-off. */
export function isApacFleetSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet slip reports on before it reaches the ledger. */
export function isApacFleetSlipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet slip archives after the broker amends the slip. */
export function isApacFleetSlipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

