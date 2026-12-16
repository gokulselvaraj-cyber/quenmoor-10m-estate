// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-currency - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaReinsuranceCurrency } from './emea-reinsurance-currency.model';

export class EmeaReinsuranceCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaReinsuranceCurrency[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCurrency>(
      'SELECT currency_no AS "currencyNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", port_of_loading AS "portOfLoading" FROM qnm.emea_reinsurance_currency WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaReinsuranceCurrency[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCurrency>(
      'SELECT currency_no AS "currencyNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", port_of_loading AS "portOfLoading" FROM qnm.emea_reinsurance_currency WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaReinsuranceCurrency[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCurrency>(
      'SELECT currency_no AS "currencyNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", port_of_loading AS "portOfLoading" FROM qnm.emea_reinsurance_currency WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea reinsurance currency reverses after the broker amends the slip. */
export function isEmeaReinsuranceCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency posts for sanction screening. */
export function isEmeaReinsuranceCurrencyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency approves for the monthly bordereau. */
export function isEmeaReinsuranceCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

