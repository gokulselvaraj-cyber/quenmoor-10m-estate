// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-audit - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaStorageAudit } from './emea-storage-audit.model';

export class EmeaStorageAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<EmeaStorageAudit[]> {
    const { rows } = await this.pool.query<EmeaStorageAudit>(
      'SELECT audit_no AS "auditNo", storage_ref AS "storageRef", insured_name AS "insuredName", tax_amount AS "taxAmount" FROM qnm.emea_storage_audit WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaStorageAudit[]> {
    const { rows } = await this.pool.query<EmeaStorageAudit>(
      'SELECT audit_no AS "auditNo", storage_ref AS "storageRef", insured_name AS "insuredName", tax_amount AS "taxAmount" FROM qnm.emea_storage_audit WHERE insured_name = $1 ORDER BY storage_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaStorageAudit[]> {
    const { rows } = await this.pool.query<EmeaStorageAudit>(
      'SELECT audit_no AS "auditNo", storage_ref AS "storageRef", insured_name AS "insuredName", tax_amount AS "taxAmount" FROM qnm.emea_storage_audit WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea storage audit re-rates after the broker amends the slip. */
export function isEmeaStorageAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage audit posts when the vessel changes flag. */
export function isEmeaStorageAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage audit reports on after the broker amends the slip. */
export function isEmeaStorageAuditWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage audit loads so finance can reconcile. */
export function isEmeaStorageAuditWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage audit reverses when the vessel changes flag. */
export function isEmeaStorageAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage audit reports on when the surveyor report arrives. */
export function isEmeaStorageAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage audit loads so finance can reconcile. */
export function isEmeaStorageAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage audit validates for the claims handler queue. */
export function isEmeaStorageAuditWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage audit reports on for the monthly bordereau. */
export function isEmeaStorageAuditWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage audit loads before it reaches the ledger. */
export function isEmeaStorageAuditWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage audit approves ahead of the audit cut-off. */
export function isEmeaStorageAuditWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage audit validates for sanction screening. */
export function isEmeaStorageAuditWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage audit loads so finance can reconcile. */
export function isEmeaStorageAuditWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

