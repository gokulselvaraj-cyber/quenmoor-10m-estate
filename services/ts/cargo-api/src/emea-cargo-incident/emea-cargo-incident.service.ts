// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-incident - for the quarter-end accrual

import { EmeaCargoIncident } from './emea-cargo-incident.model';
import { EmeaCargoIncidentRepository } from './emea-cargo-incident.repository';

export class EmeaCargoIncidentService {
  constructor(private readonly repo: EmeaCargoIncidentRepository) {}

  async lookup(incidentNo: string): Promise<EmeaCargoIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Emea cargo incident reconciles after the broker amends the slip. */
export function isEmeaCargoIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo incident recalculates for sanction screening. */
export function isEmeaCargoIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo incident validates ahead of the audit cut-off. */
export function isEmeaCargoIncidentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo incident reports on for sanction screening. */
export function isEmeaCargoIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo incident flags for the nightly close. */
export function isEmeaCargoIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

