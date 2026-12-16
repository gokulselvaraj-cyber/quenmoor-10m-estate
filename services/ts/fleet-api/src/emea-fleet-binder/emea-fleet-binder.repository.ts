// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-binder - for the nightly close

import { Pool } from 'pg';
import { EmeaFleetBinder } from './emea-fleet-binder.model';

export class EmeaFleetBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaFleetBinder[]> {
    const { rows } = await this.pool.query<EmeaFleetBinder>(
      'SELECT binder_no AS "binderNo", fleet_ref AS "fleetRef", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag" FROM qnm.emea_fleet_binder WHERE status_code = $1 ORDER BY fleet_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByBinderNo(binderNo: string): Promise<EmeaFleetBinder[]> {
    const { rows } = await this.pool.query<EmeaFleetBinder>(
      'SELECT binder_no AS "binderNo", fleet_ref AS "fleetRef", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag" FROM qnm.emea_fleet_binder WHERE binder_no = $1 ORDER BY fleet_ref LIMIT 100',
      [binderNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaFleetBinder[]> {
    const { rows } = await this.pool.query<EmeaFleetBinder>(
      'SELECT binder_no AS "binderNo", fleet_ref AS "fleetRef", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag" FROM qnm.emea_fleet_binder WHERE deductible_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea fleet binder screens for the nightly close. */
export function isEmeaFleetBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet binder re-rates ahead of the audit cut-off. */
export function isEmeaFleetBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet binder reconciles for the nightly close. */
export function isEmeaFleetBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet binder validates for the claims handler queue. */
export function isEmeaFleetBinderWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet binder flags so finance can reconcile. */
export function isEmeaFleetBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet binder approves for the quarter-end accrual. */
export function isEmeaFleetBinderWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet binder loads for the claims handler queue. */
export function isEmeaFleetBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet binder flags when the vessel changes flag. */
export function isEmeaFleetBinderWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet binder enriches for the quarter-end accrual. */
export function isEmeaFleetBinderWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

