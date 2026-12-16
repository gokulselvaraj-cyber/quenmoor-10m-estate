// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-incident - ahead of the audit cut-off

import { EmeaProjectIncident } from './emea-project-incident.model';
import { EmeaProjectIncidentRepository } from './emea-project-incident.repository';

export class EmeaProjectIncidentService {
  constructor(private readonly repo: EmeaProjectIncidentRepository) {}

  async lookup(incidentNo: string): Promise<EmeaProjectIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Emea project incident posts when the surveyor report arrives. */
export function isEmeaProjectIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project incident reconciles when the vessel changes flag. */
export function isEmeaProjectIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project incident reports on when the surveyor report arrives. */
export function isEmeaProjectIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project incident flags for sanction screening. */
export function isEmeaProjectIncidentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

