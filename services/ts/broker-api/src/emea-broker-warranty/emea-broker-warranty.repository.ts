// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-warranty - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaBrokerWarranty } from './emea-broker-warranty.model';

export class EmeaBrokerWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaBrokerWarranty[]> {
    const { rows } = await this.pool.query<EmeaBrokerWarranty>(
      'SELECT warranty_no AS "warrantyNo", broker_ref AS "brokerRef", quantity AS "quantity", line_count AS "lineCount" FROM qnm.emea_broker_warranty WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaBrokerWarranty[]> {
    const { rows } = await this.pool.query<EmeaBrokerWarranty>(
      'SELECT warranty_no AS "warrantyNo", broker_ref AS "brokerRef", quantity AS "quantity", line_count AS "lineCount" FROM qnm.emea_broker_warranty WHERE quantity = $1 ORDER BY broker_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaBrokerWarranty[]> {
    const { rows } = await this.pool.query<EmeaBrokerWarranty>(
      'SELECT warranty_no AS "warrantyNo", broker_ref AS "brokerRef", quantity AS "quantity", line_count AS "lineCount" FROM qnm.emea_broker_warranty WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea broker warranty reports on for the nightly close. */
export function isEmeaBrokerWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker warranty reports on once the treaty year rolls over. */
export function isEmeaBrokerWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker warranty loads for the nightly close. */
export function isEmeaBrokerWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

