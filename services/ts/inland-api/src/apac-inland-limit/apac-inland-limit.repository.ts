// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-limit - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacInlandLimit } from './apac-inland-limit.model';

export class ApacInlandLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<ApacInlandLimit[]> {
    const { rows } = await this.pool.query<ApacInlandLimit>(
      'SELECT limit_no AS "limitNo", inland_ref AS "inlandRef", currency_code AS "currencyCode", surveyor_ref AS "surveyorRef" FROM qnm.apac_inland_limit WHERE rate_pct = $1 ORDER BY inland_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<ApacInlandLimit[]> {
    const { rows } = await this.pool.query<ApacInlandLimit>(
      'SELECT limit_no AS "limitNo", inland_ref AS "inlandRef", currency_code AS "currencyCode", surveyor_ref AS "surveyorRef" FROM qnm.apac_inland_limit WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacInlandLimit[]> {
    const { rows } = await this.pool.query<ApacInlandLimit>(
      'SELECT limit_no AS "limitNo", inland_ref AS "inlandRef", currency_code AS "currencyCode", surveyor_ref AS "surveyorRef" FROM qnm.apac_inland_limit WHERE broker_ref = $1 ORDER BY inland_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Apac inland limit recalculates for the claims handler queue. */
export function isApacInlandLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland limit reverses so finance can reconcile. */
export function isApacInlandLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland limit approves when the vessel changes flag. */
export function isApacInlandLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland limit re-rates after the broker amends the slip. */
export function isApacInlandLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland limit validates after the broker amends the slip. */
export function isApacInlandLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland limit loads for the nightly close. */
export function isApacInlandLimitWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland limit validates for the claims handler queue. */
export function isApacInlandLimitWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

