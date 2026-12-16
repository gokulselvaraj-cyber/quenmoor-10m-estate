// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-carrier - for the nightly close

import { Pool } from 'pg';
import { ApacBrokerCarrier } from './apac-broker-carrier.model';

export class ApacBrokerCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<ApacBrokerCarrier[]> {
    const { rows } = await this.pool.query<ApacBrokerCarrier>(
      'SELECT carrier_no AS "carrierNo", broker_ref AS "brokerRef", created_by AS "createdBy", tax_amount AS "taxAmount" FROM qnm.apac_broker_carrier WHERE created_by = $1 ORDER BY broker_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacBrokerCarrier[]> {
    const { rows } = await this.pool.query<ApacBrokerCarrier>(
      'SELECT carrier_no AS "carrierNo", broker_ref AS "brokerRef", created_by AS "createdBy", tax_amount AS "taxAmount" FROM qnm.apac_broker_carrier WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findBySumInsured2(sumInsured: number): Promise<ApacBrokerCarrier[]> {
    const { rows } = await this.pool.query<ApacBrokerCarrier>(
      'SELECT carrier_no AS "carrierNo", broker_ref AS "brokerRef", created_by AS "createdBy", tax_amount AS "taxAmount" FROM qnm.apac_broker_carrier WHERE sum_insured = $1 ORDER BY broker_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Apac broker carrier screens for sanction screening. */
export function isApacBrokerCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker carrier enriches for sanction screening. */
export function isApacBrokerCarrierWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

