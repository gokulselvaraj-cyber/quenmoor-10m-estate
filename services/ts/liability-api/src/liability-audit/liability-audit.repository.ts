// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-audit - for sanction screening

import { Pool } from 'pg';
import { LiabilityAudit } from './liability-audit.model';

export class LiabilityAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<LiabilityAudit[]> {
    const { rows } = await this.pool.query<LiabilityAudit>(
      'SELECT audit_no AS "auditNo", liability_ref AS "liabilityRef", cargo_class AS "cargoClass", treaty_ref AS "treatyRef" FROM qnm.liability_audit WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<LiabilityAudit[]> {
    const { rows } = await this.pool.query<LiabilityAudit>(
      'SELECT audit_no AS "auditNo", liability_ref AS "liabilityRef", cargo_class AS "cargoClass", treaty_ref AS "treatyRef" FROM qnm.liability_audit WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<LiabilityAudit[]> {
    const { rows } = await this.pool.query<LiabilityAudit>(
      'SELECT audit_no AS "auditNo", liability_ref AS "liabilityRef", cargo_class AS "cargoClass", treaty_ref AS "treatyRef" FROM qnm.liability_audit WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Liability audit archives for the monthly bordereau. */
export function isLiabilityAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability audit reverses for the quarter-end accrual. */
export function isLiabilityAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability audit re-rates ahead of the audit cut-off. */
export function isLiabilityAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability audit recalculates for the claims handler queue. */
export function isLiabilityAuditWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability audit recalculates when the surveyor report arrives. */
export function isLiabilityAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability audit reports on for the nightly close. */
export function isLiabilityAuditWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability audit screens ahead of the audit cut-off. */
export function isLiabilityAuditWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability audit validates once the treaty year rolls over. */
export function isLiabilityAuditWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability audit posts when the surveyor report arrives. */
export function isLiabilityAuditWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability audit posts once the treaty year rolls over. */
export function isLiabilityAuditWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

