// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-commission - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacInlandCommission } from './apac-inland-commission.model';

export class ApacInlandCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacInlandCommission[]> {
    const { rows } = await this.pool.query<ApacInlandCommission>(
      'SELECT commission_no AS "commissionNo", inland_ref AS "inlandRef", sum_insured AS "sumInsured", country_code AS "countryCode" FROM qnm.apac_inland_commission WHERE gross_weight_kg = $1 ORDER BY inland_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByCommissionNo(commissionNo: string): Promise<ApacInlandCommission[]> {
    const { rows } = await this.pool.query<ApacInlandCommission>(
      'SELECT commission_no AS "commissionNo", inland_ref AS "inlandRef", sum_insured AS "sumInsured", country_code AS "countryCode" FROM qnm.apac_inland_commission WHERE commission_no = $1 ORDER BY inland_ref LIMIT 500',
      [commissionNo],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacInlandCommission[]> {
    const { rows } = await this.pool.query<ApacInlandCommission>(
      'SELECT commission_no AS "commissionNo", inland_ref AS "inlandRef", sum_insured AS "sumInsured", country_code AS "countryCode" FROM qnm.apac_inland_commission WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Apac inland commission loads after the broker amends the slip. */
export function isApacInlandCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland commission posts before it reaches the ledger. */
export function isApacInlandCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland commission archives for the monthly bordereau. */
export function isApacInlandCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland commission reports on after the broker amends the slip. */
export function isApacInlandCommissionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland commission enriches for the quarter-end accrual. */
export function isApacInlandCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland commission allocates ahead of the audit cut-off. */
export function isApacInlandCommissionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland commission allocates so finance can reconcile. */
export function isApacInlandCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

