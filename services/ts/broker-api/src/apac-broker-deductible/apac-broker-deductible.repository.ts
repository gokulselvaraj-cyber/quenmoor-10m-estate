// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-deductible - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacBrokerDeductible } from './apac-broker-deductible.model';

export class ApacBrokerDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<ApacBrokerDeductible[]> {
    const { rows } = await this.pool.query<ApacBrokerDeductible>(
      'SELECT deductible_no AS "deductibleNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", lien_flag AS "lienFlag" FROM qnm.apac_broker_deductible WHERE cargo_class = $1 ORDER BY broker_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacBrokerDeductible[]> {
    const { rows } = await this.pool.query<ApacBrokerDeductible>(
      'SELECT deductible_no AS "deductibleNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", lien_flag AS "lienFlag" FROM qnm.apac_broker_deductible WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacBrokerDeductible[]> {
    const { rows } = await this.pool.query<ApacBrokerDeductible>(
      'SELECT deductible_no AS "deductibleNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", lien_flag AS "lienFlag" FROM qnm.apac_broker_deductible WHERE settlement_date = $1 ORDER BY broker_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Apac broker deductible loads for the monthly bordereau. */
export function isApacBrokerDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker deductible posts ahead of the audit cut-off. */
export function isApacBrokerDeductibleWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

