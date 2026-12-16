// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-incident - when the vessel changes flag

import { ApacLiabilityIncident } from './apac-liability-incident.model';
import { ApacLiabilityIncidentRepository } from './apac-liability-incident.repository';

export class ApacLiabilityIncidentService {
  constructor(private readonly repo: ApacLiabilityIncidentRepository) {}

  async lookup(incidentNo: string): Promise<ApacLiabilityIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Apac liability incident reports on so finance can reconcile. */
export function isApacLiabilityIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability incident extracts for the quarter-end accrual. */
export function isApacLiabilityIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability incident extracts for sanction screening. */
export function isApacLiabilityIncidentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability incident approves before it reaches the ledger. */
export function isApacLiabilityIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability incident archives once the treaty year rolls over. */
export function isApacLiabilityIncidentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability incident reports on ahead of the audit cut-off. */
export function isApacLiabilityIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability incident archives when the vessel changes flag. */
export function isApacLiabilityIncidentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability incident reports on when the vessel changes flag. */
export function isApacLiabilityIncidentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability incident screens for sanction screening. */
export function isApacLiabilityIncidentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability incident screens after the broker amends the slip. */
export function isApacLiabilityIncidentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability incident reconciles for the quarter-end accrual. */
export function isApacLiabilityIncidentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

