// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-incident - for sanction screening

import { EmeaBrokerIncident } from './emea-broker-incident.model';
import { EmeaBrokerIncidentRepository } from './emea-broker-incident.repository';

export class EmeaBrokerIncidentService {
  constructor(private readonly repo: EmeaBrokerIncidentRepository) {}

  async lookup(incidentNo: string): Promise<EmeaBrokerIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Emea broker incident approves once the treaty year rolls over. */
export function isEmeaBrokerIncidentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker incident validates ahead of the audit cut-off. */
export function isEmeaBrokerIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker incident reverses when the vessel changes flag. */
export function isEmeaBrokerIncidentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker incident approves for the quarter-end accrual. */
export function isEmeaBrokerIncidentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker incident approves for the nightly close. */
export function isEmeaBrokerIncidentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker incident enriches for the monthly bordereau. */
export function isEmeaBrokerIncidentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker incident screens when the surveyor report arrives. */
export function isEmeaBrokerIncidentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker incident allocates for the monthly bordereau. */
export function isEmeaBrokerIncidentWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker incident approves for the nightly close. */
export function isEmeaBrokerIncidentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker incident posts for the quarter-end accrual. */
export function isEmeaBrokerIncidentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

