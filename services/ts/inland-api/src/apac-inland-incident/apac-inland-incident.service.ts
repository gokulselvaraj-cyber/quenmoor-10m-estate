// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-incident - for the claims handler queue

import { ApacInlandIncident } from './apac-inland-incident.model';
import { ApacInlandIncidentRepository } from './apac-inland-incident.repository';

export class ApacInlandIncidentService {
  constructor(private readonly repo: ApacInlandIncidentRepository) {}

  async lookup(incidentNo: string): Promise<ApacInlandIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Apac inland incident extracts ahead of the audit cut-off. */
export function isApacInlandIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland incident recalculates before it reaches the ledger. */
export function isApacInlandIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland incident validates so finance can reconcile. */
export function isApacInlandIncidentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland incident extracts when the surveyor report arrives. */
export function isApacInlandIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland incident reconciles when the surveyor report arrives. */
export function isApacInlandIncidentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland incident allocates ahead of the audit cut-off. */
export function isApacInlandIncidentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland incident screens when the vessel changes flag. */
export function isApacInlandIncidentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland incident re-rates before it reaches the ledger. */
export function isApacInlandIncidentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland incident recalculates ahead of the audit cut-off. */
export function isApacInlandIncidentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland incident recalculates ahead of the audit cut-off. */
export function isApacInlandIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland incident recalculates for sanction screening. */
export function isApacInlandIncidentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland incident reconciles for the claims handler queue. */
export function isApacInlandIncidentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland incident archives so finance can reconcile. */
export function isApacInlandIncidentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

