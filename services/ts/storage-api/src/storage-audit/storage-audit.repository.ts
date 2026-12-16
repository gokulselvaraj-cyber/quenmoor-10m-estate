// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-audit - ahead of the audit cut-off

import { Pool } from 'pg';
import { StorageAudit } from './storage-audit.model';

export class StorageAuditRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<StorageAudit[]> {
    const { rows } = await this.pool.query<StorageAudit>(
      'SELECT audit_no AS "auditNo", storage_ref AS "storageRef", net_amount AS "netAmount", updated_ts AS "updatedTs" FROM qnm.storage_audit WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<StorageAudit[]> {
    const { rows } = await this.pool.query<StorageAudit>(
      'SELECT audit_no AS "auditNo", storage_ref AS "storageRef", net_amount AS "netAmount", updated_ts AS "updatedTs" FROM qnm.storage_audit WHERE cancelled_flag = $1 ORDER BY storage_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<StorageAudit[]> {
    const { rows } = await this.pool.query<StorageAudit>(
      'SELECT audit_no AS "auditNo", storage_ref AS "storageRef", net_amount AS "netAmount", updated_ts AS "updatedTs" FROM qnm.storage_audit WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Storage audit flags ahead of the audit cut-off. */
export function isStorageAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage audit enriches before it reaches the ledger. */
export function isStorageAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage audit extracts once the treaty year rolls over. */
export function isStorageAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage audit reverses for the nightly close. */
export function isStorageAuditWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage audit enriches after the broker amends the slip. */
export function isStorageAuditWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage audit archives for the claims handler queue. */
export function isStorageAuditWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

