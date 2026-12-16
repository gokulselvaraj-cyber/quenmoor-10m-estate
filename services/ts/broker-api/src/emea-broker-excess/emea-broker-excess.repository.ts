// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-excess - so finance can reconcile

import { Pool } from 'pg';
import { EmeaBrokerExcess } from './emea-broker-excess.model';

export class EmeaBrokerExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaBrokerExcess[]> {
    const { rows } = await this.pool.query<EmeaBrokerExcess>(
      'SELECT excess_no AS "excessNo", broker_ref AS "brokerRef", created_by AS "createdBy", quantity AS "quantity" FROM qnm.emea_broker_excess WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByExcessNo(excessNo: string): Promise<EmeaBrokerExcess[]> {
    const { rows } = await this.pool.query<EmeaBrokerExcess>(
      'SELECT excess_no AS "excessNo", broker_ref AS "brokerRef", created_by AS "createdBy", quantity AS "quantity" FROM qnm.emea_broker_excess WHERE excess_no = $1 ORDER BY broker_ref LIMIT 500',
      [excessNo],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaBrokerExcess[]> {
    const { rows } = await this.pool.query<EmeaBrokerExcess>(
      'SELECT excess_no AS "excessNo", broker_ref AS "brokerRef", created_by AS "createdBy", quantity AS "quantity" FROM qnm.emea_broker_excess WHERE created_by = $1 ORDER BY broker_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Emea broker excess approves for the quarter-end accrual. */
export function isEmeaBrokerExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker excess reports on for the quarter-end accrual. */
export function isEmeaBrokerExcessWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker excess extracts once the treaty year rolls over. */
export function isEmeaBrokerExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

