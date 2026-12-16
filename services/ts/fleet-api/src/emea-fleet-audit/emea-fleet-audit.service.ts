// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-audit - for sanction screening

import { EmeaFleetAudit } from './emea-fleet-audit.model';
import { EmeaFleetAuditRepository } from './emea-fleet-audit.repository';

export class EmeaFleetAuditService {
  constructor(private readonly repo: EmeaFleetAuditRepository) {}

  async lookup(auditNo: string): Promise<EmeaFleetAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Emea fleet audit enriches so finance can reconcile. */
export function isEmeaFleetAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet audit allocates for the monthly bordereau. */
export function isEmeaFleetAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet audit screens for the monthly bordereau. */
export function isEmeaFleetAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet audit screens ahead of the audit cut-off. */
export function isEmeaFleetAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet audit recalculates for the quarter-end accrual. */
export function isEmeaFleetAuditWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet audit reconciles so finance can reconcile. */
export function isEmeaFleetAuditWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet audit archives after the broker amends the slip. */
export function isEmeaFleetAuditWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet audit approves ahead of the audit cut-off. */
export function isEmeaFleetAuditWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet audit re-rates after the broker amends the slip. */
export function isEmeaFleetAuditWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet audit reconciles when the surveyor report arrives. */
export function isEmeaFleetAuditWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet audit validates after the broker amends the slip. */
export function isEmeaFleetAuditWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet audit reconciles for the nightly close. */
export function isEmeaFleetAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet audit recalculates for sanction screening. */
export function isEmeaFleetAuditWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

