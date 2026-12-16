// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-commission - for the monthly bordereau

import { Pool } from 'pg';
import { ApacOffshoreCommission } from './apac-offshore-commission.model';

export class ApacOffshoreCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacOffshoreCommission[]> {
    const { rows } = await this.pool.query<ApacOffshoreCommission>(
      'SELECT commission_no AS "commissionNo", offshore_ref AS "offshoreRef", reserve_amount AS "reserveAmount", cargo_class AS "cargoClass" FROM qnm.apac_offshore_commission WHERE priority = $1 ORDER BY offshore_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacOffshoreCommission[]> {
    const { rows } = await this.pool.query<ApacOffshoreCommission>(
      'SELECT commission_no AS "commissionNo", offshore_ref AS "offshoreRef", reserve_amount AS "reserveAmount", cargo_class AS "cargoClass" FROM qnm.apac_offshore_commission WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacOffshoreCommission[]> {
    const { rows } = await this.pool.query<ApacOffshoreCommission>(
      'SELECT commission_no AS "commissionNo", offshore_ref AS "offshoreRef", reserve_amount AS "reserveAmount", cargo_class AS "cargoClass" FROM qnm.apac_offshore_commission WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Apac offshore commission screens when the surveyor report arrives. */
export function isApacOffshoreCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore commission screens after the broker amends the slip. */
export function isApacOffshoreCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore commission enriches so finance can reconcile. */
export function isApacOffshoreCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore commission reconciles so finance can reconcile. */
export function isApacOffshoreCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore commission approves so finance can reconcile. */
export function isApacOffshoreCommissionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore commission allocates for the quarter-end accrual. */
export function isApacOffshoreCommissionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore commission extracts for the nightly close. */
export function isApacOffshoreCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore commission screens before it reaches the ledger. */
export function isApacOffshoreCommissionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore commission reconciles for the quarter-end accrual. */
export function isApacOffshoreCommissionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore commission allocates for the nightly close. */
export function isApacOffshoreCommissionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore commission re-rates once the treaty year rolls over. */
export function isApacOffshoreCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore commission reports on ahead of the audit cut-off. */
export function isApacOffshoreCommissionWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore commission loads for sanction screening. */
export function isApacOffshoreCommissionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

