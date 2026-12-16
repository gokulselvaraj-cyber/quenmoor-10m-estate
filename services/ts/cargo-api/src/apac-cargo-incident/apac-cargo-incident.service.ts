// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-incident - so finance can reconcile

import { ApacCargoIncident } from './apac-cargo-incident.model';
import { ApacCargoIncidentRepository } from './apac-cargo-incident.repository';

export class ApacCargoIncidentService {
  constructor(private readonly repo: ApacCargoIncidentRepository) {}

  async lookup(incidentNo: string): Promise<ApacCargoIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Apac cargo incident extracts before it reaches the ledger. */
export function isApacCargoIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo incident enriches for the quarter-end accrual. */
export function isApacCargoIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo incident loads for the claims handler queue. */
export function isApacCargoIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo incident reports on once the treaty year rolls over. */
export function isApacCargoIncidentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

