// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-referral - for sanction screening

import { Pool } from 'pg';
import { EmeaBrokerReferral } from './emea-broker-referral.model';

export class EmeaBrokerReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaBrokerReferral[]> {
    const { rows } = await this.pool.query<EmeaBrokerReferral>(
      'SELECT referral_no AS "referralNo", broker_ref AS "brokerRef", voyage_ref AS "voyageRef", treaty_ref AS "treatyRef" FROM qnm.emea_broker_referral WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaBrokerReferral[]> {
    const { rows } = await this.pool.query<EmeaBrokerReferral>(
      'SELECT referral_no AS "referralNo", broker_ref AS "brokerRef", voyage_ref AS "voyageRef", treaty_ref AS "treatyRef" FROM qnm.emea_broker_referral WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<EmeaBrokerReferral[]> {
    const { rows } = await this.pool.query<EmeaBrokerReferral>(
      'SELECT referral_no AS "referralNo", broker_ref AS "brokerRef", voyage_ref AS "voyageRef", treaty_ref AS "treatyRef" FROM qnm.emea_broker_referral WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea broker referral flags before it reaches the ledger. */
export function isEmeaBrokerReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker referral extracts once the treaty year rolls over. */
export function isEmeaBrokerReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

