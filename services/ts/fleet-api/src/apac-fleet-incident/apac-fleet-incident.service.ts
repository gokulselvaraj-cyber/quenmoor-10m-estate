// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-incident - so finance can reconcile

import { ApacFleetIncident } from './apac-fleet-incident.model';
import { ApacFleetIncidentRepository } from './apac-fleet-incident.repository';

export class ApacFleetIncidentService {
  constructor(private readonly repo: ApacFleetIncidentRepository) {}

  async lookup(incidentNo: string): Promise<ApacFleetIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Apac fleet incident reverses for the monthly bordereau. */
export function isApacFleetIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet incident approves for the claims handler queue. */
export function isApacFleetIncidentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet incident flags before it reaches the ledger. */
export function isApacFleetIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet incident reports on for the monthly bordereau. */
export function isApacFleetIncidentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet incident re-rates for the monthly bordereau. */
export function isApacFleetIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet incident loads for the claims handler queue. */
export function isApacFleetIncidentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet incident recalculates so finance can reconcile. */
export function isApacFleetIncidentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet incident re-rates when the vessel changes flag. */
export function isApacFleetIncidentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

