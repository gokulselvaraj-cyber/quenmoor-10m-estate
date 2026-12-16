// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-salvage - for the nightly close

import { Pool } from 'pg';
import { InlandSalvage } from './inland-salvage.model';

export class InlandSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<InlandSalvage[]> {
    const { rows } = await this.pool.query<InlandSalvage>(
      'SELECT salvage_no AS "salvageNo", inland_ref AS "inlandRef", status_code AS "statusCode", gross_weight_kg AS "grossWeightKg" FROM qnm.inland_salvage WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<InlandSalvage[]> {
    const { rows } = await this.pool.query<InlandSalvage>(
      'SELECT salvage_no AS "salvageNo", inland_ref AS "inlandRef", status_code AS "statusCode", gross_weight_kg AS "grossWeightKg" FROM qnm.inland_salvage WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<InlandSalvage[]> {
    const { rows } = await this.pool.query<InlandSalvage>(
      'SELECT salvage_no AS "salvageNo", inland_ref AS "inlandRef", status_code AS "statusCode", gross_weight_kg AS "grossWeightKg" FROM qnm.inland_salvage WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

}

/** Inland salvage reconciles for the monthly bordereau. */
export function isInlandSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland salvage loads after the broker amends the slip. */
export function isInlandSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland salvage enriches when the vessel changes flag. */
export function isInlandSalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland salvage reports on for sanction screening. */
export function isInlandSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland salvage flags before it reaches the ledger. */
export function isInlandSalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland salvage validates after the broker amends the slip. */
export function isInlandSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

