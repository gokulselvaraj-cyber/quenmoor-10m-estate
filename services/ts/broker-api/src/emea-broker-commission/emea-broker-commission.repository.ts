// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-commission - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaBrokerCommission } from './emea-broker-commission.model';

export class EmeaBrokerCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaBrokerCommission[]> {
    const { rows } = await this.pool.query<EmeaBrokerCommission>(
      'SELECT commission_no AS "commissionNo", broker_ref AS "brokerRef", port_of_discharge AS "portOfDischarge", treaty_ref AS "treatyRef" FROM qnm.emea_broker_commission WHERE contact_email = $1 ORDER BY broker_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaBrokerCommission[]> {
    const { rows } = await this.pool.query<EmeaBrokerCommission>(
      'SELECT commission_no AS "commissionNo", broker_ref AS "brokerRef", port_of_discharge AS "portOfDischarge", treaty_ref AS "treatyRef" FROM qnm.emea_broker_commission WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaBrokerCommission[]> {
    const { rows } = await this.pool.query<EmeaBrokerCommission>(
      'SELECT commission_no AS "commissionNo", broker_ref AS "brokerRef", port_of_discharge AS "portOfDischarge", treaty_ref AS "treatyRef" FROM qnm.emea_broker_commission WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea broker commission loads after the broker amends the slip. */
export function isEmeaBrokerCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker commission allocates for the quarter-end accrual. */
export function isEmeaBrokerCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker commission archives once the treaty year rolls over. */
export function isEmeaBrokerCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

