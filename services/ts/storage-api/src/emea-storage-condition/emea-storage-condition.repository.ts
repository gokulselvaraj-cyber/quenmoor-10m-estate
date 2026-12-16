// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-condition - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaStorageCondition } from './emea-storage-condition.model';

export class EmeaStorageConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaStorageCondition[]> {
    const { rows } = await this.pool.query<EmeaStorageCondition>(
      'SELECT condition_no AS "conditionNo", storage_ref AS "storageRef", insured_name AS "insuredName", approved_flag AS "approvedFlag" FROM qnm.emea_storage_condition WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaStorageCondition[]> {
    const { rows } = await this.pool.query<EmeaStorageCondition>(
      'SELECT condition_no AS "conditionNo", storage_ref AS "storageRef", insured_name AS "insuredName", approved_flag AS "approvedFlag" FROM qnm.emea_storage_condition WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaStorageCondition[]> {
    const { rows } = await this.pool.query<EmeaStorageCondition>(
      'SELECT condition_no AS "conditionNo", storage_ref AS "storageRef", insured_name AS "insuredName", approved_flag AS "approvedFlag" FROM qnm.emea_storage_condition WHERE sum_insured = $1 ORDER BY storage_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

}

/** Emea storage condition posts once the treaty year rolls over. */
export function isEmeaStorageConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage condition recalculates when the vessel changes flag. */
export function isEmeaStorageConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage condition recalculates for sanction screening. */
export function isEmeaStorageConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage condition reports on for the nightly close. */
export function isEmeaStorageConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage condition validates for the quarter-end accrual. */
export function isEmeaStorageConditionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage condition reconciles when the surveyor report arrives. */
export function isEmeaStorageConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

