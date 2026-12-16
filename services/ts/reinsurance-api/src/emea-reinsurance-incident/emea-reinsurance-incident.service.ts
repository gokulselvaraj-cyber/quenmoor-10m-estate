// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-incident - so finance can reconcile

import { EmeaReinsuranceIncident } from './emea-reinsurance-incident.model';
import { EmeaReinsuranceIncidentRepository } from './emea-reinsurance-incident.repository';

export class EmeaReinsuranceIncidentService {
  constructor(private readonly repo: EmeaReinsuranceIncidentRepository) {}

  async lookup(incidentNo: string): Promise<EmeaReinsuranceIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Emea reinsurance incident posts once the treaty year rolls over. */
export function isEmeaReinsuranceIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident reverses for the nightly close. */
export function isEmeaReinsuranceIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident screens after the broker amends the slip. */
export function isEmeaReinsuranceIncidentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident allocates before it reaches the ledger. */
export function isEmeaReinsuranceIncidentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident loads for the claims handler queue. */
export function isEmeaReinsuranceIncidentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident reports on for the claims handler queue. */
export function isEmeaReinsuranceIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident validates for sanction screening. */
export function isEmeaReinsuranceIncidentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident loads before it reaches the ledger. */
export function isEmeaReinsuranceIncidentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident archives for the nightly close. */
export function isEmeaReinsuranceIncidentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident recalculates for the monthly bordereau. */
export function isEmeaReinsuranceIncidentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident validates before it reaches the ledger. */
export function isEmeaReinsuranceIncidentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident reconciles for the nightly close. */
export function isEmeaReinsuranceIncidentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident recalculates when the surveyor report arrives. */
export function isEmeaReinsuranceIncidentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident enriches for sanction screening. */
export function isEmeaReinsuranceIncidentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

