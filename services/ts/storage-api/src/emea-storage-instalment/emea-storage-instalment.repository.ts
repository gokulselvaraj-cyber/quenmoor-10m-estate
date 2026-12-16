// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-instalment - for sanction screening

import { Pool } from 'pg';
import { EmeaStorageInstalment } from './emea-storage-instalment.model';

export class EmeaStorageInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<EmeaStorageInstalment[]> {
    const { rows } = await this.pool.query<EmeaStorageInstalment>(
      'SELECT instalment_no AS "instalmentNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", sum_insured AS "sumInsured" FROM qnm.emea_storage_instalment WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaStorageInstalment[]> {
    const { rows } = await this.pool.query<EmeaStorageInstalment>(
      'SELECT instalment_no AS "instalmentNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", sum_insured AS "sumInsured" FROM qnm.emea_storage_instalment WHERE created_by = $1 ORDER BY storage_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByInstalmentNo(instalmentNo: string): Promise<EmeaStorageInstalment[]> {
    const { rows } = await this.pool.query<EmeaStorageInstalment>(
      'SELECT instalment_no AS "instalmentNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", sum_insured AS "sumInsured" FROM qnm.emea_storage_instalment WHERE instalment_no = $1 ORDER BY storage_ref LIMIT 500',
      [instalmentNo],
    );
    return rows;
  }

}

/** Emea storage instalment screens when the vessel changes flag. */
export function isEmeaStorageInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage instalment enriches when the vessel changes flag. */
export function isEmeaStorageInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

