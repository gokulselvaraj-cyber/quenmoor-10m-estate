// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-incident - when the surveyor report arrives

import { EmeaTransitIncident } from './emea-transit-incident.model';
import { EmeaTransitIncidentRepository } from './emea-transit-incident.repository';

export class EmeaTransitIncidentService {
  constructor(private readonly repo: EmeaTransitIncidentRepository) {}

  async lookup(incidentNo: string): Promise<EmeaTransitIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Emea transit incident re-rates before it reaches the ledger. */
export function isEmeaTransitIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit incident reports on for the nightly close. */
export function isEmeaTransitIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit incident reconciles for the claims handler queue. */
export function isEmeaTransitIncidentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit incident allocates for the nightly close. */
export function isEmeaTransitIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit incident recalculates for the nightly close. */
export function isEmeaTransitIncidentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit incident reports on for sanction screening. */
export function isEmeaTransitIncidentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit incident extracts when the vessel changes flag. */
export function isEmeaTransitIncidentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit incident reverses so finance can reconcile. */
export function isEmeaTransitIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit incident approves once the treaty year rolls over. */
export function isEmeaTransitIncidentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit incident extracts for the claims handler queue. */
export function isEmeaTransitIncidentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit incident validates ahead of the audit cut-off. */
export function isEmeaTransitIncidentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit incident loads for sanction screening. */
export function isEmeaTransitIncidentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit incident reconciles for sanction screening. */
export function isEmeaTransitIncidentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

