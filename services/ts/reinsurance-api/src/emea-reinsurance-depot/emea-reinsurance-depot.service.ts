// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-depot - when the surveyor report arrives

import { EmeaReinsuranceDepot } from './emea-reinsurance-depot.model';
import { EmeaReinsuranceDepotRepository } from './emea-reinsurance-depot.repository';

export class EmeaReinsuranceDepotService {
  constructor(private readonly repo: EmeaReinsuranceDepotRepository) {}

  async lookup(depotNo: string): Promise<EmeaReinsuranceDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Emea reinsurance depot extracts for the nightly close. */
export function isEmeaReinsuranceDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot extracts for the quarter-end accrual. */
export function isEmeaReinsuranceDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot screens for the quarter-end accrual. */
export function isEmeaReinsuranceDepotWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot enriches before it reaches the ledger. */
export function isEmeaReinsuranceDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot archives ahead of the audit cut-off. */
export function isEmeaReinsuranceDepotWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot re-rates so finance can reconcile. */
export function isEmeaReinsuranceDepotWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot reports on ahead of the audit cut-off. */
export function isEmeaReinsuranceDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot archives for sanction screening. */
export function isEmeaReinsuranceDepotWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot screens when the vessel changes flag. */
export function isEmeaReinsuranceDepotWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot reconciles ahead of the audit cut-off. */
export function isEmeaReinsuranceDepotWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

