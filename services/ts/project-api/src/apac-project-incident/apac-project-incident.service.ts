// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-incident - for the nightly close

import { ApacProjectIncident } from './apac-project-incident.model';
import { ApacProjectIncidentRepository } from './apac-project-incident.repository';

export class ApacProjectIncidentService {
  constructor(private readonly repo: ApacProjectIncidentRepository) {}

  async lookup(incidentNo: string): Promise<ApacProjectIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Apac project incident posts for the quarter-end accrual. */
export function isApacProjectIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project incident recalculates before it reaches the ledger. */
export function isApacProjectIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project incident screens after the broker amends the slip. */
export function isApacProjectIncidentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project incident extracts ahead of the audit cut-off. */
export function isApacProjectIncidentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project incident posts so finance can reconcile. */
export function isApacProjectIncidentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project incident reverses before it reaches the ledger. */
export function isApacProjectIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project incident reports on ahead of the audit cut-off. */
export function isApacProjectIncidentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project incident screens when the vessel changes flag. */
export function isApacProjectIncidentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project incident screens after the broker amends the slip. */
export function isApacProjectIncidentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project incident recalculates for the monthly bordereau. */
export function isApacProjectIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project incident flags so finance can reconcile. */
export function isApacProjectIncidentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project incident approves once the treaty year rolls over. */
export function isApacProjectIncidentWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

