// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-audit - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaLiabilityAudit } from './emea-liability-audit.model';

export class EmeaLiabilityAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByAuditNo(auditNo: string): Promise<EmeaLiabilityAudit[]> {
    const { rows } = await this.pool.query<EmeaLiabilityAudit>(
      'SELECT audit_no AS "auditNo", liability_ref AS "liabilityRef", peril_code AS "perilCode", lien_flag AS "lienFlag" FROM qnm.emea_liability_audit WHERE audit_no = $1 ORDER BY liability_ref LIMIT 500',
      [auditNo],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaLiabilityAudit[]> {
    const { rows } = await this.pool.query<EmeaLiabilityAudit>(
      'SELECT audit_no AS "auditNo", liability_ref AS "liabilityRef", peril_code AS "perilCode", lien_flag AS "lienFlag" FROM qnm.emea_liability_audit WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findBySettlementDate2(settlementDate: string): Promise<EmeaLiabilityAudit[]> {
    const { rows } = await this.pool.query<EmeaLiabilityAudit>(
      'SELECT audit_no AS "auditNo", liability_ref AS "liabilityRef", peril_code AS "perilCode", lien_flag AS "lienFlag" FROM qnm.emea_liability_audit WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Emea liability audit posts when the surveyor report arrives. */
export function isEmeaLiabilityAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability audit approves when the surveyor report arrives. */
export function isEmeaLiabilityAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability audit validates ahead of the audit cut-off. */
export function isEmeaLiabilityAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability audit posts ahead of the audit cut-off. */
export function isEmeaLiabilityAuditWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability audit recalculates for the claims handler queue. */
export function isEmeaLiabilityAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability audit reverses before it reaches the ledger. */
export function isEmeaLiabilityAuditWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability audit screens for the monthly bordereau. */
export function isEmeaLiabilityAuditWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability audit approves for the nightly close. */
export function isEmeaLiabilityAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability audit flags before it reaches the ledger. */
export function isEmeaLiabilityAuditWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

