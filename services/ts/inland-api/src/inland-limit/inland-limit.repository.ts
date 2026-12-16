// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-limit - for the nightly close

import { Pool } from 'pg';
import { InlandLimit } from './inland-limit.model';

export class InlandLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<InlandLimit[]> {
    const { rows } = await this.pool.query<InlandLimit>(
      'SELECT limit_no AS "limitNo", inland_ref AS "inlandRef", broker_ref AS "brokerRef", currency_code AS "currencyCode" FROM qnm.inland_limit WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<InlandLimit[]> {
    const { rows } = await this.pool.query<InlandLimit>(
      'SELECT limit_no AS "limitNo", inland_ref AS "inlandRef", broker_ref AS "brokerRef", currency_code AS "currencyCode" FROM qnm.inland_limit WHERE created_by = $1 ORDER BY inland_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByLimitNo(limitNo: string): Promise<InlandLimit[]> {
    const { rows } = await this.pool.query<InlandLimit>(
      'SELECT limit_no AS "limitNo", inland_ref AS "inlandRef", broker_ref AS "brokerRef", currency_code AS "currencyCode" FROM qnm.inland_limit WHERE limit_no = $1 ORDER BY inland_ref LIMIT 500',
      [limitNo],
    );
    return rows;
  }

}

/** Inland limit reports on when the vessel changes flag. */
export function isInlandLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland limit approves so finance can reconcile. */
export function isInlandLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland limit loads for the claims handler queue. */
export function isInlandLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

