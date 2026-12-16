// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-incident - when the surveyor report arrives

import { EmeaLiabilityIncident } from './emea-liability-incident.model';
import { EmeaLiabilityIncidentRepository } from './emea-liability-incident.repository';

export class EmeaLiabilityIncidentService {
  constructor(private readonly repo: EmeaLiabilityIncidentRepository) {}

  async lookup(incidentNo: string): Promise<EmeaLiabilityIncident[]> {
    return this.repo.findByIncidentNo(incidentNo);
  }
}

/** Emea liability incident loads for the claims handler queue. */
export function isEmeaLiabilityIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability incident recalculates so finance can reconcile. */
export function isEmeaLiabilityIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability incident recalculates before it reaches the ledger. */
export function isEmeaLiabilityIncidentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability incident reconciles so finance can reconcile. */
export function isEmeaLiabilityIncidentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability incident validates for the claims handler queue. */
export function isEmeaLiabilityIncidentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability incident approves so finance can reconcile. */
export function isEmeaLiabilityIncidentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability incident reconciles when the surveyor report arrives. */
export function isEmeaLiabilityIncidentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability incident approves ahead of the audit cut-off. */
export function isEmeaLiabilityIncidentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability incident reports on for the nightly close. */
export function isEmeaLiabilityIncidentWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability incident flags once the treaty year rolls over. */
export function isEmeaLiabilityIncidentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability incident posts for the quarter-end accrual. */
export function isEmeaLiabilityIncidentWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability incident reconciles ahead of the audit cut-off. */
export function isEmeaLiabilityIncidentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability incident validates for the claims handler queue. */
export function isEmeaLiabilityIncidentWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability incident approves so finance can reconcile. */
export function isEmeaLiabilityIncidentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability incident reconciles for the claims handler queue. */
export function isEmeaLiabilityIncidentWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

