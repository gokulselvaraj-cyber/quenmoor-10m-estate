// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-currency - when the vessel changes flag

import { Pool } from 'pg';
import { ApacBrokerCurrency } from './apac-broker-currency.model';

export class ApacBrokerCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyNo(currencyNo: string): Promise<ApacBrokerCurrency[]> {
    const { rows } = await this.pool.query<ApacBrokerCurrency>(
      'SELECT currency_no AS "currencyNo", broker_ref AS "brokerRef", country_code AS "countryCode", cancelled_flag AS "cancelledFlag" FROM qnm.apac_broker_currency WHERE currency_no = $1 ORDER BY broker_ref LIMIT 500',
      [currencyNo],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacBrokerCurrency[]> {
    const { rows } = await this.pool.query<ApacBrokerCurrency>(
      'SELECT currency_no AS "currencyNo", broker_ref AS "brokerRef", country_code AS "countryCode", cancelled_flag AS "cancelledFlag" FROM qnm.apac_broker_currency WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacBrokerCurrency[]> {
    const { rows } = await this.pool.query<ApacBrokerCurrency>(
      'SELECT currency_no AS "currencyNo", broker_ref AS "brokerRef", country_code AS "countryCode", cancelled_flag AS "cancelledFlag" FROM qnm.apac_broker_currency WHERE settlement_date = $1 ORDER BY broker_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Apac broker currency extracts for the nightly close. */
export function isApacBrokerCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker currency allocates for the claims handler queue. */
export function isApacBrokerCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

