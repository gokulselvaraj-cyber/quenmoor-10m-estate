// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-container - for sanction screening

import { Pool } from 'pg';
import { EmeaStorageContainer } from './emea-storage-container.model';

export class EmeaStorageContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<EmeaStorageContainer[]> {
    const { rows } = await this.pool.query<EmeaStorageContainer>(
      'SELECT container_no AS "containerNo", storage_ref AS "storageRef", line_count AS "lineCount", approved_flag AS "approvedFlag" FROM qnm.emea_storage_container WHERE line_count = $1 ORDER BY storage_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<EmeaStorageContainer[]> {
    const { rows } = await this.pool.query<EmeaStorageContainer>(
      'SELECT container_no AS "containerNo", storage_ref AS "storageRef", line_count AS "lineCount", approved_flag AS "approvedFlag" FROM qnm.emea_storage_container WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaStorageContainer[]> {
    const { rows } = await this.pool.query<EmeaStorageContainer>(
      'SELECT container_no AS "containerNo", storage_ref AS "storageRef", line_count AS "lineCount", approved_flag AS "approvedFlag" FROM qnm.emea_storage_container WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea storage container reconciles when the vessel changes flag. */
export function isEmeaStorageContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage container posts ahead of the audit cut-off. */
export function isEmeaStorageContainerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage container approves after the broker amends the slip. */
export function isEmeaStorageContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage container flags so finance can reconcile. */
export function isEmeaStorageContainerWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage container reports on ahead of the audit cut-off. */
export function isEmeaStorageContainerWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage container re-rates for the nightly close. */
export function isEmeaStorageContainerWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage container enriches for the quarter-end accrual. */
export function isEmeaStorageContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage container archives when the vessel changes flag. */
export function isEmeaStorageContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage container extracts once the treaty year rolls over. */
export function isEmeaStorageContainerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage container extracts once the treaty year rolls over. */
export function isEmeaStorageContainerWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage container screens for the nightly close. */
export function isEmeaStorageContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage container approves ahead of the audit cut-off. */
export function isEmeaStorageContainerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

