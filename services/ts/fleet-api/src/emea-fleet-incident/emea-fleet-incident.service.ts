// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-incident - after the broker amends the slip

import { EmeaFleetIncident } from './emea-fleet-incident.model';
import { EmeaFleetIncidentRepository } from './emea-fleet-incident.repository';

export class EmeaFleetIncidentService {
  constructor(private readonly repo: EmeaFleetIncidentRepository) {}

  async lookup(incidentNo: string): Promise<EmeaFleetIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Emea fleet incident posts so finance can reconcile. */
export function isEmeaFleetIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet incident loads when the vessel changes flag. */
export function isEmeaFleetIncidentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet incident screens so finance can reconcile. */
export function isEmeaFleetIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet incident allocates after the broker amends the slip. */
export function isEmeaFleetIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet incident archives for sanction screening. */
export function isEmeaFleetIncidentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet incident extracts once the treaty year rolls over. */
export function isEmeaFleetIncidentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

