// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-incident - for the monthly bordereau

import { ApacReinsuranceIncident } from './apac-reinsurance-incident.model';
import { ApacReinsuranceIncidentRepository } from './apac-reinsurance-incident.repository';

export class ApacReinsuranceIncidentService {
  constructor(private readonly repo: ApacReinsuranceIncidentRepository) {}

  async lookup(incidentNo: string): Promise<ApacReinsuranceIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Apac reinsurance incident recalculates for the claims handler queue. */
export function isApacReinsuranceIncidentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident archives for the monthly bordereau. */
export function isApacReinsuranceIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident archives so finance can reconcile. */
export function isApacReinsuranceIncidentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident screens so finance can reconcile. */
export function isApacReinsuranceIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident loads so finance can reconcile. */
export function isApacReinsuranceIncidentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident loads for sanction screening. */
export function isApacReinsuranceIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance incident reverses for the claims handler queue. */
export function isApacReinsuranceIncidentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

