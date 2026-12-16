// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-incident - for the claims handler queue

import { EmeaMarineIncident } from './emea-marine-incident.model';
import { EmeaMarineIncidentRepository } from './emea-marine-incident.repository';

export class EmeaMarineIncidentService {
  constructor(private readonly repo: EmeaMarineIncidentRepository) {}

  async lookup(incidentNo: string): Promise<EmeaMarineIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Emea marine incident archives for the quarter-end accrual. */
export function isEmeaMarineIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine incident flags so finance can reconcile. */
export function isEmeaMarineIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine incident screens so finance can reconcile. */
export function isEmeaMarineIncidentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine incident reports on so finance can reconcile. */
export function isEmeaMarineIncidentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

