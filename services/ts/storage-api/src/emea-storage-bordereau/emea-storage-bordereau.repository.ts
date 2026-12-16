// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-bordereau - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaStorageBordereau } from './emea-storage-bordereau.model';

export class EmeaStorageBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaStorageBordereau[]> {
    const { rows } = await this.pool.query<EmeaStorageBordereau>(
      'SELECT bordereau_no AS "bordereauNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", created_by AS "createdBy" FROM qnm.emea_storage_bordereau WHERE lien_flag = $1 ORDER BY storage_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaStorageBordereau[]> {
    const { rows } = await this.pool.query<EmeaStorageBordereau>(
      'SELECT bordereau_no AS "bordereauNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", created_by AS "createdBy" FROM qnm.emea_storage_bordereau WHERE remarks = $1 ORDER BY storage_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaStorageBordereau[]> {
    const { rows } = await this.pool.query<EmeaStorageBordereau>(
      'SELECT bordereau_no AS "bordereauNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", created_by AS "createdBy" FROM qnm.emea_storage_bordereau WHERE created_by = $1 ORDER BY storage_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Emea storage bordereau validates for the monthly bordereau. */
export function isEmeaStorageBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau reverses so finance can reconcile. */
export function isEmeaStorageBordereauWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau approves when the vessel changes flag. */
export function isEmeaStorageBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau re-rates for the nightly close. */
export function isEmeaStorageBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

