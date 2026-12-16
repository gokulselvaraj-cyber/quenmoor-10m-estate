// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-audit - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaBrokerAudit } from './emea-broker-audit.model';

export class EmeaBrokerAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaBrokerAudit[]> {
    const { rows } = await this.pool.query<EmeaBrokerAudit>(
      'SELECT audit_no AS "auditNo", broker_ref AS "brokerRef", lien_flag AS "lienFlag", container_count AS "containerCount" FROM qnm.emea_broker_audit WHERE status_code = $1 ORDER BY broker_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaBrokerAudit[]> {
    const { rows } = await this.pool.query<EmeaBrokerAudit>(
      'SELECT audit_no AS "auditNo", broker_ref AS "brokerRef", lien_flag AS "lienFlag", container_count AS "containerCount" FROM qnm.emea_broker_audit WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaBrokerAudit[]> {
    const { rows } = await this.pool.query<EmeaBrokerAudit>(
      'SELECT audit_no AS "auditNo", broker_ref AS "brokerRef", lien_flag AS "lienFlag", container_count AS "containerCount" FROM qnm.emea_broker_audit WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Emea broker audit validates once the treaty year rolls over. */
export function isEmeaBrokerAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker audit reconciles when the surveyor report arrives. */
export function isEmeaBrokerAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker audit approves after the broker amends the slip. */
export function isEmeaBrokerAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker audit screens for sanction screening. */
export function isEmeaBrokerAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker audit enriches for the claims handler queue. */
export function isEmeaBrokerAuditWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker audit enriches so finance can reconcile. */
export function isEmeaBrokerAuditWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

