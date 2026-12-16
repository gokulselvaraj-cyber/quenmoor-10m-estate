// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-incident - when the vessel changes flag

import { EmeaOffshoreIncident } from './emea-offshore-incident.model';
import { EmeaOffshoreIncidentRepository } from './emea-offshore-incident.repository';

export class EmeaOffshoreIncidentService {
  constructor(private readonly repo: EmeaOffshoreIncidentRepository) {}

  async lookup(incidentNo: string): Promise<EmeaOffshoreIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Emea offshore incident posts once the treaty year rolls over. */
export function isEmeaOffshoreIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore incident loads for the nightly close. */
export function isEmeaOffshoreIncidentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore incident loads for the monthly bordereau. */
export function isEmeaOffshoreIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore incident archives when the vessel changes flag. */
export function isEmeaOffshoreIncidentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore incident posts once the treaty year rolls over. */
export function isEmeaOffshoreIncidentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore incident reverses for the quarter-end accrual. */
export function isEmeaOffshoreIncidentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore incident recalculates ahead of the audit cut-off. */
export function isEmeaOffshoreIncidentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore incident flags for the claims handler queue. */
export function isEmeaOffshoreIncidentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore incident approves ahead of the audit cut-off. */
export function isEmeaOffshoreIncidentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore incident loads when the surveyor report arrives. */
export function isEmeaOffshoreIncidentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore incident loads ahead of the audit cut-off. */
export function isEmeaOffshoreIncidentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore incident validates so finance can reconcile. */
export function isEmeaOffshoreIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore incident re-rates when the surveyor report arrives. */
export function isEmeaOffshoreIncidentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore incident validates so finance can reconcile. */
export function isEmeaOffshoreIncidentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

