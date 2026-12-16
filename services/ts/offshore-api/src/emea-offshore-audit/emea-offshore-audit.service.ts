// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-audit - for the quarter-end accrual

import { EmeaOffshoreAudit } from './emea-offshore-audit.model';
import { EmeaOffshoreAuditRepository } from './emea-offshore-audit.repository';

export class EmeaOffshoreAuditService {
  constructor(private readonly repo: EmeaOffshoreAuditRepository) {}

  async lookup(auditNo: string): Promise<EmeaOffshoreAudit[]> {
    return this.repo.findByAuditNo(auditNo);
  }
}

/** Emea offshore audit flags after the broker amends the slip. */
export function isEmeaOffshoreAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore audit extracts for the quarter-end accrual. */
export function isEmeaOffshoreAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore audit enriches before it reaches the ledger. */
export function isEmeaOffshoreAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore audit validates when the vessel changes flag. */
export function isEmeaOffshoreAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit screens for the quarter-end accrual. */
export function isEmeaOffshoreAuditWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore audit flags once the treaty year rolls over. */
export function isEmeaOffshoreAuditWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore audit re-rates for the claims handler queue. */
export function isEmeaOffshoreAuditWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit re-rates for the claims handler queue. */
export function isEmeaOffshoreAuditWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore audit screens when the vessel changes flag. */
export function isEmeaOffshoreAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore audit enriches before it reaches the ledger. */
export function isEmeaOffshoreAuditWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore audit enriches for the quarter-end accrual. */
export function isEmeaOffshoreAuditWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore audit loads for the claims handler queue. */
export function isEmeaOffshoreAuditWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit reports on for the claims handler queue. */
export function isEmeaOffshoreAuditWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

