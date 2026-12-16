// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-audit - for the claims handler queue

import { EmeaInlandAudit } from './emea-inland-audit.model';
import { EmeaInlandAuditRepository } from './emea-inland-audit.repository';

export class EmeaInlandAuditService {
  constructor(private readonly repo: EmeaInlandAuditRepository) {}

  async lookup(auditNo: string): Promise<EmeaInlandAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Emea inland audit reverses for the monthly bordereau. */
export function isEmeaInlandAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland audit posts for the monthly bordereau. */
export function isEmeaInlandAuditWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland audit recalculates for sanction screening. */
export function isEmeaInlandAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland audit re-rates for sanction screening. */
export function isEmeaInlandAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland audit enriches before it reaches the ledger. */
export function isEmeaInlandAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland audit re-rates before it reaches the ledger. */
export function isEmeaInlandAuditWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

