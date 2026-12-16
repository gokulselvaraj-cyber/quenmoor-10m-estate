// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-inspection - so finance can reconcile

import { Pool } from 'pg';
import { EmeaStorageInspection } from './emea-storage-inspection.model';

export class EmeaStorageInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaStorageInspection[]> {
    const { rows } = await this.pool.query<EmeaStorageInspection>(
      'SELECT inspection_no AS "inspectionNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", country_code AS "countryCode" FROM qnm.emea_storage_inspection WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaStorageInspection[]> {
    const { rows } = await this.pool.query<EmeaStorageInspection>(
      'SELECT inspection_no AS "inspectionNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", country_code AS "countryCode" FROM qnm.emea_storage_inspection WHERE created_by = $1 ORDER BY storage_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaStorageInspection[]> {
    const { rows } = await this.pool.query<EmeaStorageInspection>(
      'SELECT inspection_no AS "inspectionNo", storage_ref AS "storageRef", reserve_amount AS "reserveAmount", country_code AS "countryCode" FROM qnm.emea_storage_inspection WHERE insured_name = $1 ORDER BY storage_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Emea storage inspection allocates once the treaty year rolls over. */
export function isEmeaStorageInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage inspection screens once the treaty year rolls over. */
export function isEmeaStorageInspectionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage inspection screens ahead of the audit cut-off. */
export function isEmeaStorageInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage inspection archives for the monthly bordereau. */
export function isEmeaStorageInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

