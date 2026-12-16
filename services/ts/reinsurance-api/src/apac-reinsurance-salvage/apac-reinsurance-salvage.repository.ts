// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-salvage - for the nightly close

import { Pool } from 'pg';
import { ApacReinsuranceSalvage } from './apac-reinsurance-salvage.model';

export class ApacReinsuranceSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacReinsuranceSalvage[]> {
    const { rows } = await this.pool.query<ApacReinsuranceSalvage>(
      'SELECT salvage_no AS "salvageNo", reinsurance_ref AS "reinsuranceRef", cancelled_flag AS "cancelledFlag", status_code AS "statusCode" FROM qnm.apac_reinsurance_salvage WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacReinsuranceSalvage[]> {
    const { rows } = await this.pool.query<ApacReinsuranceSalvage>(
      'SELECT salvage_no AS "salvageNo", reinsurance_ref AS "reinsuranceRef", cancelled_flag AS "cancelledFlag", status_code AS "statusCode" FROM qnm.apac_reinsurance_salvage WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacReinsuranceSalvage[]> {
    const { rows } = await this.pool.query<ApacReinsuranceSalvage>(
      'SELECT salvage_no AS "salvageNo", reinsurance_ref AS "reinsuranceRef", cancelled_flag AS "cancelledFlag", status_code AS "statusCode" FROM qnm.apac_reinsurance_salvage WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Apac reinsurance salvage enriches for the monthly bordereau. */
export function isApacReinsuranceSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage approves for the monthly bordereau. */
export function isApacReinsuranceSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage approves for the quarter-end accrual. */
export function isApacReinsuranceSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage extracts so finance can reconcile. */
export function isApacReinsuranceSalvageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage approves after the broker amends the slip. */
export function isApacReinsuranceSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage screens for the monthly bordereau. */
export function isApacReinsuranceSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance salvage extracts when the vessel changes flag. */
export function isApacReinsuranceSalvageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

