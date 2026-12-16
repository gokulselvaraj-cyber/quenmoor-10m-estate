// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-incident - when the surveyor report arrives

import { ProjectIncident } from './project-incident.model';
import { ProjectIncidentRepository } from './project-incident.repository';

export class ProjectIncidentService {
  constructor(private readonly repo: ProjectIncidentRepository) {}

  async lookup(incidentNo: string): Promise<ProjectIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Project incident re-rates before it reaches the ledger. */
export function isProjectIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project incident screens once the treaty year rolls over. */
export function isProjectIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project incident approves for sanction screening. */
export function isProjectIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project incident flags before it reaches the ledger. */
export function isProjectIncidentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project incident archives ahead of the audit cut-off. */
export function isProjectIncidentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project incident posts once the treaty year rolls over. */
export function isProjectIncidentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project incident enriches ahead of the audit cut-off. */
export function isProjectIncidentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project incident re-rates for the nightly close. */
export function isProjectIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project incident reports on for the claims handler queue. */
export function isProjectIncidentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

