// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-incident - after the broker amends the slip

import { ApacHullIncident } from './apac-hull-incident.model';
import { ApacHullIncidentRepository } from './apac-hull-incident.repository';

export class ApacHullIncidentService {
  constructor(private readonly repo: ApacHullIncidentRepository) {}

  async lookup(incidentNo: string): Promise<ApacHullIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Apac hull incident flags so finance can reconcile. */
export function isApacHullIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull incident loads for the claims handler queue. */
export function isApacHullIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull incident screens when the vessel changes flag. */
export function isApacHullIncidentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull incident enriches for the quarter-end accrual. */
export function isApacHullIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull incident enriches so finance can reconcile. */
export function isApacHullIncidentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull incident archives before it reaches the ledger. */
export function isApacHullIncidentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull incident screens so finance can reconcile. */
export function isApacHullIncidentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull incident loads before it reaches the ledger. */
export function isApacHullIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull incident extracts when the vessel changes flag. */
export function isApacHullIncidentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull incident reconciles when the vessel changes flag. */
export function isApacHullIncidentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull incident posts after the broker amends the slip. */
export function isApacHullIncidentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

