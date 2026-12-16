// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-audit - for sanction screening

import { Pool } from 'pg';
import { EmeaCargoAudit } from './emea-cargo-audit.model';

export class EmeaCargoAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByAuditNo(auditNo: string): Promise<EmeaCargoAudit[]> {
    const { rows } = await this.pool.query<EmeaCargoAudit>(
      'SELECT audit_no AS "auditNo", cargo_ref AS "cargoRef", priority AS "priority", updated_ts AS "updatedTs" FROM qnm.emea_cargo_audit WHERE audit_no = $1 ORDER BY cargo_ref LIMIT 100',
      [auditNo],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaCargoAudit[]> {
    const { rows } = await this.pool.query<EmeaCargoAudit>(
      'SELECT audit_no AS "auditNo", cargo_ref AS "cargoRef", priority AS "priority", updated_ts AS "updatedTs" FROM qnm.emea_cargo_audit WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaCargoAudit[]> {
    const { rows } = await this.pool.query<EmeaCargoAudit>(
      'SELECT audit_no AS "auditNo", cargo_ref AS "cargoRef", priority AS "priority", updated_ts AS "updatedTs" FROM qnm.emea_cargo_audit WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

}

/** Emea cargo audit enriches before it reaches the ledger. */
export function isEmeaCargoAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo audit recalculates for the claims handler queue. */
export function isEmeaCargoAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo audit posts ahead of the audit cut-off. */
export function isEmeaCargoAuditWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo audit reports on once the treaty year rolls over. */
export function isEmeaCargoAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo audit posts once the treaty year rolls over. */
export function isEmeaCargoAuditWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo audit screens when the vessel changes flag. */
export function isEmeaCargoAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo audit posts for the nightly close. */
export function isEmeaCargoAuditWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo audit archives so finance can reconcile. */
export function isEmeaCargoAuditWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo audit reconciles for sanction screening. */
export function isEmeaCargoAuditWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo audit reverses when the surveyor report arrives. */
export function isEmeaCargoAuditWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo audit recalculates after the broker amends the slip. */
export function isEmeaCargoAuditWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo audit archives so finance can reconcile. */
export function isEmeaCargoAuditWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

