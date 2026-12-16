// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-renewal - once the treaty year rolls over

import { EmeaFleetRenewal } from './emea-fleet-renewal.model';
import { EmeaFleetRenewalRepository } from './emea-fleet-renewal.repository';

export class EmeaFleetRenewalService {
  constructor(private readonly repo: EmeaFleetRenewalRepository) {}

  async lookup(renewalNo: string): Promise<EmeaFleetRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Emea fleet renewal loads when the vessel changes flag. */
export function isEmeaFleetRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal enriches ahead of the audit cut-off. */
export function isEmeaFleetRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal archives when the surveyor report arrives. */
export function isEmeaFleetRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal loads before it reaches the ledger. */
export function isEmeaFleetRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal archives before it reaches the ledger. */
export function isEmeaFleetRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal screens when the surveyor report arrives. */
export function isEmeaFleetRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal allocates for the quarter-end accrual. */
export function isEmeaFleetRenewalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal posts for the claims handler queue. */
export function isEmeaFleetRenewalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal allocates before it reaches the ledger. */
export function isEmeaFleetRenewalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal enriches for the monthly bordereau. */
export function isEmeaFleetRenewalWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal flags for the claims handler queue. */
export function isEmeaFleetRenewalWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal allocates for the monthly bordereau. */
export function isEmeaFleetRenewalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal extracts when the surveyor report arrives. */
export function isEmeaFleetRenewalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal recalculates for the nightly close. */
export function isEmeaFleetRenewalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

