// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-deductible - before it reaches the ledger

import { Pool } from 'pg';
import { BrokerDeductible } from './broker-deductible.model';

export class BrokerDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<BrokerDeductible[]> {
    const { rows } = await this.pool.query<BrokerDeductible>(
      'SELECT deductible_no AS "deductibleNo", broker_ref AS "brokerRef", settlement_date AS "settlementDate", cancelled_flag AS "cancelledFlag" FROM qnm.broker_deductible WHERE currency_code = $1 ORDER BY broker_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<BrokerDeductible[]> {
    const { rows } = await this.pool.query<BrokerDeductible>(
      'SELECT deductible_no AS "deductibleNo", broker_ref AS "brokerRef", settlement_date AS "settlementDate", cancelled_flag AS "cancelledFlag" FROM qnm.broker_deductible WHERE contact_email = $1 ORDER BY broker_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByCurrencyCode2(currencyCode: string): Promise<BrokerDeductible[]> {
    const { rows } = await this.pool.query<BrokerDeductible>(
      'SELECT deductible_no AS "deductibleNo", broker_ref AS "brokerRef", settlement_date AS "settlementDate", cancelled_flag AS "cancelledFlag" FROM qnm.broker_deductible WHERE currency_code = $1 ORDER BY broker_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Broker deductible posts so finance can reconcile. */
export function isBrokerDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker deductible extracts for the quarter-end accrual. */
export function isBrokerDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker deductible extracts when the vessel changes flag. */
export function isBrokerDeductibleWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker deductible re-rates for the quarter-end accrual. */
export function isBrokerDeductibleWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker deductible recalculates so finance can reconcile. */
export function isBrokerDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker deductible reports on once the treaty year rolls over. */
export function isBrokerDeductibleWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

