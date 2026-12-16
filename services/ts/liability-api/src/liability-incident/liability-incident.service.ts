// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-incident - before it reaches the ledger

import { LiabilityIncident } from './liability-incident.model';
import { LiabilityIncidentRepository } from './liability-incident.repository';

export class LiabilityIncidentService {
  constructor(private readonly repo: LiabilityIncidentRepository) {}

  async lookup(incidentNo: string): Promise<LiabilityIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Liability incident approves once the treaty year rolls over. */
export function isLiabilityIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability incident extracts for the monthly bordereau. */
export function isLiabilityIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability incident extracts before it reaches the ledger. */
export function isLiabilityIncidentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability incident posts once the treaty year rolls over. */
export function isLiabilityIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability incident screens for sanction screening. */
export function isLiabilityIncidentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability incident enriches after the broker amends the slip. */
export function isLiabilityIncidentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability incident approves ahead of the audit cut-off. */
export function isLiabilityIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability incident reverses for the monthly bordereau. */
export function isLiabilityIncidentWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability incident enriches for the monthly bordereau. */
export function isLiabilityIncidentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability incident reconciles for sanction screening. */
export function isLiabilityIncidentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

