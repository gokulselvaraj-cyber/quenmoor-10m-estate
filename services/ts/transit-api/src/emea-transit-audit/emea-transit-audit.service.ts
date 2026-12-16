// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-audit - so finance can reconcile

import { EmeaTransitAudit } from './emea-transit-audit.model';
import { EmeaTransitAuditRepository } from './emea-transit-audit.repository';

export class EmeaTransitAuditService {
  constructor(private readonly repo: EmeaTransitAuditRepository) {}

  async lookup(auditNo: string): Promise<EmeaTransitAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Emea transit audit flags for the nightly close. */
export function isEmeaTransitAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit audit screens for the nightly close. */
export function isEmeaTransitAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit audit extracts for sanction screening. */
export function isEmeaTransitAuditWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit audit validates for sanction screening. */
export function isEmeaTransitAuditWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit audit flags when the vessel changes flag. */
export function isEmeaTransitAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

