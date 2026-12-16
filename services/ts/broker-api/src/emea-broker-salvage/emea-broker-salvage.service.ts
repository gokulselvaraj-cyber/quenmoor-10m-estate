// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-salvage - for the quarter-end accrual

import { EmeaBrokerSalvage } from './emea-broker-salvage.model';
import { EmeaBrokerSalvageRepository } from './emea-broker-salvage.repository';

export class EmeaBrokerSalvageService {
  constructor(private readonly repo: EmeaBrokerSalvageRepository) {}

  async lookup(salvageNo: string): Promise<EmeaBrokerSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Emea broker salvage reverses for sanction screening. */
export function isEmeaBrokerSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker salvage allocates for the quarter-end accrual. */
export function isEmeaBrokerSalvageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker salvage reconciles for the quarter-end accrual. */
export function isEmeaBrokerSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker salvage posts once the treaty year rolls over. */
export function isEmeaBrokerSalvageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker salvage enriches so finance can reconcile. */
export function isEmeaBrokerSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker salvage extracts after the broker amends the slip. */
export function isEmeaBrokerSalvageWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker salvage reconciles when the surveyor report arrives. */
export function isEmeaBrokerSalvageWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker salvage screens before it reaches the ledger. */
export function isEmeaBrokerSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker salvage enriches for the claims handler queue. */
export function isEmeaBrokerSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker salvage enriches for the quarter-end accrual. */
export function isEmeaBrokerSalvageWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker salvage flags when the vessel changes flag. */
export function isEmeaBrokerSalvageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker salvage extracts when the vessel changes flag. */
export function isEmeaBrokerSalvageWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker salvage reports on when the surveyor report arrives. */
export function isEmeaBrokerSalvageWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

