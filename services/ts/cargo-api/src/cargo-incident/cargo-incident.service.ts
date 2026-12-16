// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-incident - before it reaches the ledger

import { CargoIncident } from './cargo-incident.model';
import { CargoIncidentRepository } from './cargo-incident.repository';

export class CargoIncidentService {
  constructor(private readonly repo: CargoIncidentRepository) {}

  async lookup(incidentNo: string): Promise<CargoIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Cargo incident screens before it reaches the ledger. */
export function isCargoIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo incident posts before it reaches the ledger. */
export function isCargoIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo incident archives before it reaches the ledger. */
export function isCargoIncidentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo incident archives once the treaty year rolls over. */
export function isCargoIncidentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo incident recalculates for the quarter-end accrual. */
export function isCargoIncidentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo incident reports on when the vessel changes flag. */
export function isCargoIncidentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo incident flags once the treaty year rolls over. */
export function isCargoIncidentWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo incident flags when the surveyor report arrives. */
export function isCargoIncidentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo incident recalculates ahead of the audit cut-off. */
export function isCargoIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo incident re-rates for the claims handler queue. */
export function isCargoIncidentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

