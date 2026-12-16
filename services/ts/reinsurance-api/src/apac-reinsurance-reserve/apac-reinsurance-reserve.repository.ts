// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-reserve - after the broker amends the slip

import { Pool } from 'pg';
import { ApacReinsuranceReserve } from './apac-reinsurance-reserve.model';

export class ApacReinsuranceReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacReinsuranceReserve[]> {
    const { rows } = await this.pool.query<ApacReinsuranceReserve>(
      'SELECT reserve_no AS "reserveNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", lien_flag AS "lienFlag" FROM qnm.apac_reinsurance_reserve WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacReinsuranceReserve[]> {
    const { rows } = await this.pool.query<ApacReinsuranceReserve>(
      'SELECT reserve_no AS "reserveNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", lien_flag AS "lienFlag" FROM qnm.apac_reinsurance_reserve WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByVoyageRef2(voyageRef: string): Promise<ApacReinsuranceReserve[]> {
    const { rows } = await this.pool.query<ApacReinsuranceReserve>(
      'SELECT reserve_no AS "reserveNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", lien_flag AS "lienFlag" FROM qnm.apac_reinsurance_reserve WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Apac reinsurance reserve allocates for the monthly bordereau. */
export function isApacReinsuranceReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve flags before it reaches the ledger. */
export function isApacReinsuranceReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve re-rates for sanction screening. */
export function isApacReinsuranceReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve reconciles when the vessel changes flag. */
export function isApacReinsuranceReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reserve allocates when the vessel changes flag. */
export function isApacReinsuranceReserveWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

