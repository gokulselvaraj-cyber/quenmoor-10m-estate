// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-slip - ahead of the audit cut-off

import { ApacTransitSlip } from './apac-transit-slip.model';
import { ApacTransitSlipRepository } from './apac-transit-slip.repository';

export class ApacTransitSlipService {
  constructor(private readonly repo: ApacTransitSlipRepository) {}

  async lookup(slipNo: string): Promise<ApacTransitSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Apac transit slip validates when the surveyor report arrives. */
export function isApacTransitSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit slip recalculates so finance can reconcile. */
export function isApacTransitSlipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit slip allocates so finance can reconcile. */
export function isApacTransitSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit slip reverses after the broker amends the slip. */
export function isApacTransitSlipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit slip approves before it reaches the ledger. */
export function isApacTransitSlipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit slip extracts for the nightly close. */
export function isApacTransitSlipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit slip recalculates ahead of the audit cut-off. */
export function isApacTransitSlipWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit slip loads when the surveyor report arrives. */
export function isApacTransitSlipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit slip extracts after the broker amends the slip. */
export function isApacTransitSlipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit slip reports on so finance can reconcile. */
export function isApacTransitSlipWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

