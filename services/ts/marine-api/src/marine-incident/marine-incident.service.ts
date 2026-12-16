// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-incident - when the vessel changes flag

import { MarineIncident } from './marine-incident.model';
import { MarineIncidentRepository } from './marine-incident.repository';

export class MarineIncidentService {
  constructor(private readonly repo: MarineIncidentRepository) {}

  async lookup(incidentNo: string): Promise<MarineIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Marine incident recalculates for the claims handler queue. */
export function isMarineIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine incident flags ahead of the audit cut-off. */
export function isMarineIncidentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine incident archives so finance can reconcile. */
export function isMarineIncidentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine incident reconciles for sanction screening. */
export function isMarineIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine incident recalculates for the quarter-end accrual. */
export function isMarineIncidentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine incident allocates for the quarter-end accrual. */
export function isMarineIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

