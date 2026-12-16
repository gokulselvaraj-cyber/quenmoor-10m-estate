// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-adjuster - before it reaches the ledger

import { Pool } from 'pg';
import { ApacLiabilityAdjuster } from './apac-liability-adjuster.model';

export class ApacLiabilityAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<ApacLiabilityAdjuster[]> {
    const { rows } = await this.pool.query<ApacLiabilityAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", liability_ref AS "liabilityRef", settlement_date AS "settlementDate", remarks AS "remarks" FROM qnm.apac_liability_adjuster WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacLiabilityAdjuster[]> {
    const { rows } = await this.pool.query<ApacLiabilityAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", liability_ref AS "liabilityRef", settlement_date AS "settlementDate", remarks AS "remarks" FROM qnm.apac_liability_adjuster WHERE remarks = $1 ORDER BY liability_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacLiabilityAdjuster[]> {
    const { rows } = await this.pool.query<ApacLiabilityAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", liability_ref AS "liabilityRef", settlement_date AS "settlementDate", remarks AS "remarks" FROM qnm.apac_liability_adjuster WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Apac liability adjuster validates when the surveyor report arrives. */
export function isApacLiabilityAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster flags for the monthly bordereau. */
export function isApacLiabilityAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster reports on for the nightly close. */
export function isApacLiabilityAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster archives ahead of the audit cut-off. */
export function isApacLiabilityAdjusterWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster reports on after the broker amends the slip. */
export function isApacLiabilityAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster screens after the broker amends the slip. */
export function isApacLiabilityAdjusterWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

