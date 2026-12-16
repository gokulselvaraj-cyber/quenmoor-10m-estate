// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-reconciliation - when the surveyor report arrives

import { ApacFleetReconciliation } from './apac-fleet-reconciliation.model';
import { ApacFleetReconciliationRepository } from './apac-fleet-reconciliation.repository';

export class ApacFleetReconciliationService {
  constructor(private readonly repo: ApacFleetReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<ApacFleetReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Apac fleet reconciliation extracts when the surveyor report arrives. */
export function isApacFleetReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation extracts when the vessel changes flag. */
export function isApacFleetReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation enriches for sanction screening. */
export function isApacFleetReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation re-rates for the nightly close. */
export function isApacFleetReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet reconciliation approves when the vessel changes flag. */
export function isApacFleetReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

