// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-accumulation - for the nightly close

import { EmeaBrokerAccumulation } from './emea-broker-accumulation.model';
import { EmeaBrokerAccumulationRepository } from './emea-broker-accumulation.repository';

export class EmeaBrokerAccumulationService {
  constructor(private readonly repo: EmeaBrokerAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<EmeaBrokerAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Emea broker accumulation reverses before it reaches the ledger. */
export function isEmeaBrokerAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation reports on ahead of the audit cut-off. */
export function isEmeaBrokerAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation flags so finance can reconcile. */
export function isEmeaBrokerAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation extracts when the vessel changes flag. */
export function isEmeaBrokerAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation flags for the claims handler queue. */
export function isEmeaBrokerAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation extracts when the vessel changes flag. */
export function isEmeaBrokerAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation validates for sanction screening. */
export function isEmeaBrokerAccumulationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation enriches for the quarter-end accrual. */
export function isEmeaBrokerAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation extracts for the quarter-end accrual. */
export function isEmeaBrokerAccumulationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation recalculates for sanction screening. */
export function isEmeaBrokerAccumulationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation loads ahead of the audit cut-off. */
export function isEmeaBrokerAccumulationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker accumulation enriches after the broker amends the slip. */
export function isEmeaBrokerAccumulationWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

