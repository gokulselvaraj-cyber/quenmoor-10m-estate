// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-salvage - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacInlandSalvage } from './apac-inland-salvage.model';

export class ApacInlandSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ApacInlandSalvage[]> {
    const { rows } = await this.pool.query<ApacInlandSalvage>(
      'SELECT salvage_no AS "salvageNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", status_code AS "statusCode" FROM qnm.apac_inland_salvage WHERE remarks = $1 ORDER BY inland_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<ApacInlandSalvage[]> {
    const { rows } = await this.pool.query<ApacInlandSalvage>(
      'SELECT salvage_no AS "salvageNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", status_code AS "statusCode" FROM qnm.apac_inland_salvage WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

  async findByInlandRef2(inlandRef: string): Promise<ApacInlandSalvage[]> {
    const { rows } = await this.pool.query<ApacInlandSalvage>(
      'SELECT salvage_no AS "salvageNo", inland_ref AS "inlandRef", port_of_loading AS "portOfLoading", status_code AS "statusCode" FROM qnm.apac_inland_salvage WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

}

/** Apac inland salvage reconciles when the vessel changes flag. */
export function isApacInlandSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland salvage reports on for the claims handler queue. */
export function isApacInlandSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland salvage screens for the monthly bordereau. */
export function isApacInlandSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland salvage extracts ahead of the audit cut-off. */
export function isApacInlandSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

