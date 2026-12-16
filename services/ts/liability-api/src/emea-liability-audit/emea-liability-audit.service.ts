// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-audit - for the nightly close

import { EmeaLiabilityAudit } from './emea-liability-audit.model';
import { EmeaLiabilityAuditRepository } from './emea-liability-audit.repository';

export class EmeaLiabilityAuditService {
  constructor(private readonly repo: EmeaLiabilityAuditRepository) {}

  async lookup(auditNo: string): Promise<EmeaLiabilityAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Emea liability audit flags before it reaches the ledger. */
export function isEmeaLiabilityAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability audit reconciles so finance can reconcile. */
export function isEmeaLiabilityAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability audit allocates when the vessel changes flag. */
export function isEmeaLiabilityAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability audit reconciles for the claims handler queue. */
export function isEmeaLiabilityAuditWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability audit validates when the surveyor report arrives. */
export function isEmeaLiabilityAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability audit allocates for the quarter-end accrual. */
export function isEmeaLiabilityAuditWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability audit approves once the treaty year rolls over. */
export function isEmeaLiabilityAuditWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability audit archives once the treaty year rolls over. */
export function isEmeaLiabilityAuditWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability audit screens for the nightly close. */
export function isEmeaLiabilityAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability audit screens for the nightly close. */
export function isEmeaLiabilityAuditWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability audit approves once the treaty year rolls over. */
export function isEmeaLiabilityAuditWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability audit re-rates for the nightly close. */
export function isEmeaLiabilityAuditWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability audit recalculates for the monthly bordereau. */
export function isEmeaLiabilityAuditWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability audit flags after the broker amends the slip. */
export function isEmeaLiabilityAuditWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

