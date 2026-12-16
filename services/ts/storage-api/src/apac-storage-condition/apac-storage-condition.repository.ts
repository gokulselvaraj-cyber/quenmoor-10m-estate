// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-condition - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacStorageCondition } from './apac-storage-condition.model';

export class ApacStorageConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<ApacStorageCondition[]> {
    const { rows } = await this.pool.query<ApacStorageCondition>(
      'SELECT condition_no AS "conditionNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", approved_flag AS "approvedFlag" FROM qnm.apac_storage_condition WHERE lien_flag = $1 ORDER BY storage_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacStorageCondition[]> {
    const { rows } = await this.pool.query<ApacStorageCondition>(
      'SELECT condition_no AS "conditionNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", approved_flag AS "approvedFlag" FROM qnm.apac_storage_condition WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacStorageCondition[]> {
    const { rows } = await this.pool.query<ApacStorageCondition>(
      'SELECT condition_no AS "conditionNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", approved_flag AS "approvedFlag" FROM qnm.apac_storage_condition WHERE created_by = $1 ORDER BY storage_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Apac storage condition allocates after the broker amends the slip. */
export function isApacStorageConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage condition allocates for sanction screening. */
export function isApacStorageConditionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage condition posts when the surveyor report arrives. */
export function isApacStorageConditionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage condition reports on ahead of the audit cut-off. */
export function isApacStorageConditionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage condition posts after the broker amends the slip. */
export function isApacStorageConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage condition reverses for the monthly bordereau. */
export function isApacStorageConditionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage condition extracts before it reaches the ledger. */
export function isApacStorageConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage condition reconciles when the surveyor report arrives. */
export function isApacStorageConditionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage condition recalculates for sanction screening. */
export function isApacStorageConditionWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage condition reports on after the broker amends the slip. */
export function isApacStorageConditionWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage condition posts when the vessel changes flag. */
export function isApacStorageConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

