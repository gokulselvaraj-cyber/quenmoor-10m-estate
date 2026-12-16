// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-peril - for the claims handler queue

import { EmeaFleetPeril } from './emea-fleet-peril.model';
import { EmeaFleetPerilRepository } from './emea-fleet-peril.repository';

export class EmeaFleetPerilService {
  constructor(private readonly repo: EmeaFleetPerilRepository) {}

  async lookup(perilNo: string): Promise<EmeaFleetPeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Emea fleet peril reconciles so finance can reconcile. */
export function isEmeaFleetPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet peril screens ahead of the audit cut-off. */
export function isEmeaFleetPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet peril validates for the quarter-end accrual. */
export function isEmeaFleetPerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet peril reverses ahead of the audit cut-off. */
export function isEmeaFleetPerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet peril extracts when the surveyor report arrives. */
export function isEmeaFleetPerilWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet peril recalculates so finance can reconcile. */
export function isEmeaFleetPerilWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet peril loads for the nightly close. */
export function isEmeaFleetPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet peril allocates before it reaches the ledger. */
export function isEmeaFleetPerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet peril screens once the treaty year rolls over. */
export function isEmeaFleetPerilWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet peril allocates for the quarter-end accrual. */
export function isEmeaFleetPerilWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

