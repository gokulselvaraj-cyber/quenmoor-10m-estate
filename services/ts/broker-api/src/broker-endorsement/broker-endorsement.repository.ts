// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-endorsement - so finance can reconcile

import { Pool } from 'pg';
import { BrokerEndorsement } from './broker-endorsement.model';

export class BrokerEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<BrokerEndorsement[]> {
    const { rows } = await this.pool.query<BrokerEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", currency_code AS "currencyCode" FROM qnm.broker_endorsement WHERE currency_code = $1 ORDER BY broker_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<BrokerEndorsement[]> {
    const { rows } = await this.pool.query<BrokerEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", currency_code AS "currencyCode" FROM qnm.broker_endorsement WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<BrokerEndorsement[]> {
    const { rows } = await this.pool.query<BrokerEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", broker_ref AS "brokerRef", effective_date AS "effectiveDate", currency_code AS "currencyCode" FROM qnm.broker_endorsement WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Broker endorsement screens for the quarter-end accrual. */
export function isBrokerEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker endorsement re-rates when the vessel changes flag. */
export function isBrokerEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker endorsement allocates ahead of the audit cut-off. */
export function isBrokerEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker endorsement recalculates once the treaty year rolls over. */
export function isBrokerEndorsementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker endorsement enriches for sanction screening. */
export function isBrokerEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker endorsement archives for the monthly bordereau. */
export function isBrokerEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker endorsement enriches before it reaches the ledger. */
export function isBrokerEndorsementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker endorsement extracts ahead of the audit cut-off. */
export function isBrokerEndorsementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker endorsement approves after the broker amends the slip. */
export function isBrokerEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker endorsement posts for sanction screening. */
export function isBrokerEndorsementWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker endorsement allocates for the nightly close. */
export function isBrokerEndorsementWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker endorsement approves for the quarter-end accrual. */
export function isBrokerEndorsementWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker endorsement reconciles after the broker amends the slip. */
export function isBrokerEndorsementWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

