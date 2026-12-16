// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-audit - once the treaty year rolls over

import { EmeaReinsuranceAudit } from './emea-reinsurance-audit.model';
import { EmeaReinsuranceAuditRepository } from './emea-reinsurance-audit.repository';

export class EmeaReinsuranceAuditService {
  constructor(private readonly repo: EmeaReinsuranceAuditRepository) {}

  async lookup(auditNo: string): Promise<EmeaReinsuranceAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Emea reinsurance audit reverses for the nightly close. */
export function isEmeaReinsuranceAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance audit enriches for the nightly close. */
export function isEmeaReinsuranceAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance audit posts so finance can reconcile. */
export function isEmeaReinsuranceAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance audit extracts after the broker amends the slip. */
export function isEmeaReinsuranceAuditWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance audit recalculates when the vessel changes flag. */
export function isEmeaReinsuranceAuditWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

