// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-incident - so finance can reconcile

import { ApacTransitIncident } from './apac-transit-incident.model';
import { ApacTransitIncidentRepository } from './apac-transit-incident.repository';

export class ApacTransitIncidentService {
  constructor(private readonly repo: ApacTransitIncidentRepository) {}

  async lookup(incidentNo: string): Promise<ApacTransitIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Apac transit incident enriches when the surveyor report arrives. */
export function isApacTransitIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit incident re-rates for the monthly bordereau. */
export function isApacTransitIncidentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit incident reports on after the broker amends the slip. */
export function isApacTransitIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit incident archives for sanction screening. */
export function isApacTransitIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit incident recalculates before it reaches the ledger. */
export function isApacTransitIncidentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

