// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-warranty - so finance can reconcile

import { Pool } from 'pg';
import { ApacBrokerWarranty } from './apac-broker-warranty.model';

export class ApacBrokerWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacBrokerWarranty[]> {
    const { rows } = await this.pool.query<ApacBrokerWarranty>(
      'SELECT warranty_no AS "warrantyNo", broker_ref AS "brokerRef", sum_insured AS "sumInsured", settlement_date AS "settlementDate" FROM qnm.apac_broker_warranty WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacBrokerWarranty[]> {
    const { rows } = await this.pool.query<ApacBrokerWarranty>(
      'SELECT warranty_no AS "warrantyNo", broker_ref AS "brokerRef", sum_insured AS "sumInsured", settlement_date AS "settlementDate" FROM qnm.apac_broker_warranty WHERE settlement_date = $1 ORDER BY broker_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacBrokerWarranty[]> {
    const { rows } = await this.pool.query<ApacBrokerWarranty>(
      'SELECT warranty_no AS "warrantyNo", broker_ref AS "brokerRef", sum_insured AS "sumInsured", settlement_date AS "settlementDate" FROM qnm.apac_broker_warranty WHERE created_ts = $1 ORDER BY broker_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Apac broker warranty reverses for the quarter-end accrual. */
export function isApacBrokerWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker warranty enriches for sanction screening. */
export function isApacBrokerWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker warranty flags so finance can reconcile. */
export function isApacBrokerWarrantyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

