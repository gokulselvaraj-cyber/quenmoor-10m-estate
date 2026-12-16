// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-audit - for the quarter-end accrual

import { EmeaCargoAudit } from './emea-cargo-audit.model';
import { EmeaCargoAuditRepository } from './emea-cargo-audit.repository';

export class EmeaCargoAuditService {
  constructor(private readonly repo: EmeaCargoAuditRepository) {}

  async lookup(auditNo: string): Promise<EmeaCargoAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Emea cargo audit reconciles before it reaches the ledger. */
export function isEmeaCargoAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo audit archives when the vessel changes flag. */
export function isEmeaCargoAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo audit flags ahead of the audit cut-off. */
export function isEmeaCargoAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo audit allocates for sanction screening. */
export function isEmeaCargoAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo audit extracts for sanction screening. */
export function isEmeaCargoAuditWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo audit posts for the quarter-end accrual. */
export function isEmeaCargoAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

