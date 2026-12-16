// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-carrier - ahead of the audit cut-off

import { Pool } from 'pg';
import { BrokerCarrier } from './broker-carrier.model';

export class BrokerCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<BrokerCarrier[]> {
    const { rows } = await this.pool.query<BrokerCarrier>(
      'SELECT carrier_no AS "carrierNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", effective_date AS "effectiveDate" FROM qnm.broker_carrier WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<BrokerCarrier[]> {
    const { rows } = await this.pool.query<BrokerCarrier>(
      'SELECT carrier_no AS "carrierNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", effective_date AS "effectiveDate" FROM qnm.broker_carrier WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<BrokerCarrier[]> {
    const { rows } = await this.pool.query<BrokerCarrier>(
      'SELECT carrier_no AS "carrierNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", effective_date AS "effectiveDate" FROM qnm.broker_carrier WHERE contact_email = $1 ORDER BY broker_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Broker carrier loads for the quarter-end accrual. */
export function isBrokerCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker carrier reconciles before it reaches the ledger. */
export function isBrokerCarrierWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker carrier screens once the treaty year rolls over. */
export function isBrokerCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker carrier approves for the quarter-end accrual. */
export function isBrokerCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker carrier loads for sanction screening. */
export function isBrokerCarrierWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker carrier enriches when the surveyor report arrives. */
export function isBrokerCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker carrier approves for the monthly bordereau. */
export function isBrokerCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker carrier reverses for the quarter-end accrual. */
export function isBrokerCarrierWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker carrier loads for the nightly close. */
export function isBrokerCarrierWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

