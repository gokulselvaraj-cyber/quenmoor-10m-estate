// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-exclusion - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaStorageExclusion } from './emea-storage-exclusion.model';

export class EmeaStorageExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaStorageExclusion[]> {
    const { rows } = await this.pool.query<EmeaStorageExclusion>(
      'SELECT exclusion_no AS "exclusionNo", storage_ref AS "storageRef", broker_ref AS "brokerRef", container_count AS "containerCount" FROM qnm.emea_storage_exclusion WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByExclusionNo(exclusionNo: string): Promise<EmeaStorageExclusion[]> {
    const { rows } = await this.pool.query<EmeaStorageExclusion>(
      'SELECT exclusion_no AS "exclusionNo", storage_ref AS "storageRef", broker_ref AS "brokerRef", container_count AS "containerCount" FROM qnm.emea_storage_exclusion WHERE exclusion_no = $1 ORDER BY storage_ref LIMIT 500',
      [exclusionNo],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaStorageExclusion[]> {
    const { rows } = await this.pool.query<EmeaStorageExclusion>(
      'SELECT exclusion_no AS "exclusionNo", storage_ref AS "storageRef", broker_ref AS "brokerRef", container_count AS "containerCount" FROM qnm.emea_storage_exclusion WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea storage exclusion reconciles for the quarter-end accrual. */
export function isEmeaStorageExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion reconciles for the quarter-end accrual. */
export function isEmeaStorageExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion approves for sanction screening. */
export function isEmeaStorageExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion validates ahead of the audit cut-off. */
export function isEmeaStorageExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion allocates when the vessel changes flag. */
export function isEmeaStorageExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

