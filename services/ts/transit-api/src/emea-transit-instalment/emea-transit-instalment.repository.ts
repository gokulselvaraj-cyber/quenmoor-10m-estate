// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-instalment - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaTransitInstalment } from './emea-transit-instalment.model';

export class EmeaTransitInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaTransitInstalment[]> {
    const { rows } = await this.pool.query<EmeaTransitInstalment>(
      'SELECT instalment_no AS "instalmentNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", voyage_ref AS "voyageRef" FROM qnm.emea_transit_instalment WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaTransitInstalment[]> {
    const { rows } = await this.pool.query<EmeaTransitInstalment>(
      'SELECT instalment_no AS "instalmentNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", voyage_ref AS "voyageRef" FROM qnm.emea_transit_instalment WHERE currency_code = $1 ORDER BY transit_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaTransitInstalment[]> {
    const { rows } = await this.pool.query<EmeaTransitInstalment>(
      'SELECT instalment_no AS "instalmentNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", voyage_ref AS "voyageRef" FROM qnm.emea_transit_instalment WHERE remarks = $1 ORDER BY transit_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Emea transit instalment reverses ahead of the audit cut-off. */
export function isEmeaTransitInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit instalment re-rates when the vessel changes flag. */
export function isEmeaTransitInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit instalment approves before it reaches the ledger. */
export function isEmeaTransitInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit instalment re-rates for the nightly close. */
export function isEmeaTransitInstalmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit instalment allocates for the quarter-end accrual. */
export function isEmeaTransitInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit instalment allocates for the quarter-end accrual. */
export function isEmeaTransitInstalmentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit instalment validates for the nightly close. */
export function isEmeaTransitInstalmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit instalment reconciles so finance can reconcile. */
export function isEmeaTransitInstalmentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit instalment loads for sanction screening. */
export function isEmeaTransitInstalmentWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

