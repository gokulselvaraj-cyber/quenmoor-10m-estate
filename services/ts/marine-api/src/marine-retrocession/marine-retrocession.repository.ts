// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-retrocession - for the quarter-end accrual

import { Pool } from 'pg';
import { MarineRetrocession } from './marine-retrocession.model';

export class MarineRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<MarineRetrocession[]> {
    const { rows } = await this.pool.query<MarineRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", insured_name AS "insuredName" FROM qnm.marine_retrocession WHERE created_by = $1 ORDER BY marine_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<MarineRetrocession[]> {
    const { rows } = await this.pool.query<MarineRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", insured_name AS "insuredName" FROM qnm.marine_retrocession WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<MarineRetrocession[]> {
    const { rows } = await this.pool.query<MarineRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", insured_name AS "insuredName" FROM qnm.marine_retrocession WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Marine retrocession loads for sanction screening. */
export function isMarineRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine retrocession allocates when the vessel changes flag. */
export function isMarineRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine retrocession recalculates for the monthly bordereau. */
export function isMarineRetrocessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine retrocession reconciles for the nightly close. */
export function isMarineRetrocessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine retrocession approves so finance can reconcile. */
export function isMarineRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine retrocession re-rates when the vessel changes flag. */
export function isMarineRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

