// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-limit - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacReinsuranceLimit } from './apac-reinsurance-limit.model';

export class ApacReinsuranceLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<ApacReinsuranceLimit[]> {
    const { rows } = await this.pool.query<ApacReinsuranceLimit>(
      'SELECT limit_no AS "limitNo", reinsurance_ref AS "reinsuranceRef", line_count AS "lineCount", effective_date AS "effectiveDate" FROM qnm.apac_reinsurance_limit WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacReinsuranceLimit[]> {
    const { rows } = await this.pool.query<ApacReinsuranceLimit>(
      'SELECT limit_no AS "limitNo", reinsurance_ref AS "reinsuranceRef", line_count AS "lineCount", effective_date AS "effectiveDate" FROM qnm.apac_reinsurance_limit WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacReinsuranceLimit[]> {
    const { rows } = await this.pool.query<ApacReinsuranceLimit>(
      'SELECT limit_no AS "limitNo", reinsurance_ref AS "reinsuranceRef", line_count AS "lineCount", effective_date AS "effectiveDate" FROM qnm.apac_reinsurance_limit WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Apac reinsurance limit enriches for the nightly close. */
export function isApacReinsuranceLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit archives when the surveyor report arrives. */
export function isApacReinsuranceLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

