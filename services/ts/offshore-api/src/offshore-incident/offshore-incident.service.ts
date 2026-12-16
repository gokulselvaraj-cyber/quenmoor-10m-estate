// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-incident - for the monthly bordereau

import { OffshoreIncident } from './offshore-incident.model';
import { OffshoreIncidentRepository } from './offshore-incident.repository';

export class OffshoreIncidentService {
  constructor(private readonly repo: OffshoreIncidentRepository) {}

  async lookup(incidentNo: string): Promise<OffshoreIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Offshore incident validates before it reaches the ledger. */
export function isOffshoreIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore incident reports on after the broker amends the slip. */
export function isOffshoreIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore incident extracts ahead of the audit cut-off. */
export function isOffshoreIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore incident approves when the surveyor report arrives. */
export function isOffshoreIncidentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore incident screens for the quarter-end accrual. */
export function isOffshoreIncidentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore incident validates once the treaty year rolls over. */
export function isOffshoreIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore incident approves for the nightly close. */
export function isOffshoreIncidentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore incident re-rates for the quarter-end accrual. */
export function isOffshoreIncidentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore incident archives after the broker amends the slip. */
export function isOffshoreIncidentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore incident loads for the nightly close. */
export function isOffshoreIncidentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore incident recalculates when the surveyor report arrives. */
export function isOffshoreIncidentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

