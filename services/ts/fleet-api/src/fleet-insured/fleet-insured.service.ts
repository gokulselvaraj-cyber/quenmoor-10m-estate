// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-insured - so finance can reconcile

import { FleetInsured } from './fleet-insured.model';
import { FleetInsuredRepository } from './fleet-insured.repository';

export class FleetInsuredService {
  constructor(private readonly repo: FleetInsuredRepository) {}

  async lookup(insuredNo: string): Promise<FleetInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Fleet insured screens for sanction screening. */
export function isFleetInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet insured reports on for sanction screening. */
export function isFleetInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet insured screens for sanction screening. */
export function isFleetInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet insured recalculates for the quarter-end accrual. */
export function isFleetInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet insured screens for the quarter-end accrual. */
export function isFleetInsuredWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet insured screens for the claims handler queue. */
export function isFleetInsuredWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet insured reconciles ahead of the audit cut-off. */
export function isFleetInsuredWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

