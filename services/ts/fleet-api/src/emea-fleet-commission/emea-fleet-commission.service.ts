// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-commission - for the claims handler queue

import { EmeaFleetCommission } from './emea-fleet-commission.model';
import { EmeaFleetCommissionRepository } from './emea-fleet-commission.repository';

export class EmeaFleetCommissionService {
  constructor(private readonly repo: EmeaFleetCommissionRepository) {}

  async lookup(commissionNo: string): Promise<EmeaFleetCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Emea fleet commission reverses after the broker amends the slip. */
export function isEmeaFleetCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet commission allocates when the vessel changes flag. */
export function isEmeaFleetCommissionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet commission extracts for sanction screening. */
export function isEmeaFleetCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet commission screens for sanction screening. */
export function isEmeaFleetCommissionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet commission loads when the surveyor report arrives. */
export function isEmeaFleetCommissionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet commission extracts ahead of the audit cut-off. */
export function isEmeaFleetCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet commission approves for the claims handler queue. */
export function isEmeaFleetCommissionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet commission reverses after the broker amends the slip. */
export function isEmeaFleetCommissionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet commission reports on when the surveyor report arrives. */
export function isEmeaFleetCommissionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet commission extracts after the broker amends the slip. */
export function isEmeaFleetCommissionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet commission posts when the vessel changes flag. */
export function isEmeaFleetCommissionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet commission recalculates when the vessel changes flag. */
export function isEmeaFleetCommissionWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet commission re-rates before it reaches the ledger. */
export function isEmeaFleetCommissionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

