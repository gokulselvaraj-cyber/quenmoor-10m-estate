// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-premium - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaBrokerPremium } from './emea-broker-premium.model';

export class EmeaBrokerPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaBrokerPremium[]> {
    const { rows } = await this.pool.query<EmeaBrokerPremium>(
      'SELECT premium_no AS "premiumNo", broker_ref AS "brokerRef", line_count AS "lineCount", tax_amount AS "taxAmount" FROM qnm.emea_broker_premium WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaBrokerPremium[]> {
    const { rows } = await this.pool.query<EmeaBrokerPremium>(
      'SELECT premium_no AS "premiumNo", broker_ref AS "brokerRef", line_count AS "lineCount", tax_amount AS "taxAmount" FROM qnm.emea_broker_premium WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaBrokerPremium[]> {
    const { rows } = await this.pool.query<EmeaBrokerPremium>(
      'SELECT premium_no AS "premiumNo", broker_ref AS "brokerRef", line_count AS "lineCount", tax_amount AS "taxAmount" FROM qnm.emea_broker_premium WHERE quantity = $1 ORDER BY broker_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Emea broker premium allocates for the claims handler queue. */
export function isEmeaBrokerPremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker premium enriches ahead of the audit cut-off. */
export function isEmeaBrokerPremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker premium flags once the treaty year rolls over. */
export function isEmeaBrokerPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker premium flags after the broker amends the slip. */
export function isEmeaBrokerPremiumWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

