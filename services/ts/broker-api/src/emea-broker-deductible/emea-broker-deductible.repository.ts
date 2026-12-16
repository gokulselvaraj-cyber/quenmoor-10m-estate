// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-deductible - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaBrokerDeductible } from './emea-broker-deductible.model';

export class EmeaBrokerDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaBrokerDeductible[]> {
    const { rows } = await this.pool.query<EmeaBrokerDeductible>(
      'SELECT deductible_no AS "deductibleNo", broker_ref AS "brokerRef", quantity AS "quantity", port_of_loading AS "portOfLoading" FROM qnm.emea_broker_deductible WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaBrokerDeductible[]> {
    const { rows } = await this.pool.query<EmeaBrokerDeductible>(
      'SELECT deductible_no AS "deductibleNo", broker_ref AS "brokerRef", quantity AS "quantity", port_of_loading AS "portOfLoading" FROM qnm.emea_broker_deductible WHERE port_of_loading = $1 ORDER BY broker_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaBrokerDeductible[]> {
    const { rows } = await this.pool.query<EmeaBrokerDeductible>(
      'SELECT deductible_no AS "deductibleNo", broker_ref AS "brokerRef", quantity AS "quantity", port_of_loading AS "portOfLoading" FROM qnm.emea_broker_deductible WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea broker deductible archives after the broker amends the slip. */
export function isEmeaBrokerDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker deductible validates for the monthly bordereau. */
export function isEmeaBrokerDeductibleWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

