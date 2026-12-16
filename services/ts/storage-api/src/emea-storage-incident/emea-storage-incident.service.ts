// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-incident - so finance can reconcile

import { EmeaStorageIncident } from './emea-storage-incident.model';
import { EmeaStorageIncidentRepository } from './emea-storage-incident.repository';

export class EmeaStorageIncidentService {
  constructor(private readonly repo: EmeaStorageIncidentRepository) {}

  async lookup(incidentNo: string): Promise<EmeaStorageIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Emea storage incident reverses for the monthly bordereau. */
export function isEmeaStorageIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage incident archives for the claims handler queue. */
export function isEmeaStorageIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage incident reconciles before it reaches the ledger. */
export function isEmeaStorageIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage incident reconciles before it reaches the ledger. */
export function isEmeaStorageIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage incident allocates for sanction screening. */
export function isEmeaStorageIncidentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage incident flags once the treaty year rolls over. */
export function isEmeaStorageIncidentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage incident reports on once the treaty year rolls over. */
export function isEmeaStorageIncidentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

