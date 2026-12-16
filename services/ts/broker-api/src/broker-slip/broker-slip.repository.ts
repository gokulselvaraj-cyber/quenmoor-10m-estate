// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-slip - for the claims handler queue

import { Pool } from 'pg';
import { BrokerSlip } from './broker-slip.model';

export class BrokerSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<BrokerSlip[]> {
    const { rows } = await this.pool.query<BrokerSlip>(
      'SELECT slip_no AS "slipNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", deductible_amount AS "deductibleAmount" FROM qnm.broker_slip WHERE status_code = $1 ORDER BY broker_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<BrokerSlip[]> {
    const { rows } = await this.pool.query<BrokerSlip>(
      'SELECT slip_no AS "slipNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", deductible_amount AS "deductibleAmount" FROM qnm.broker_slip WHERE peril_code = $1 ORDER BY broker_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<BrokerSlip[]> {
    const { rows } = await this.pool.query<BrokerSlip>(
      'SELECT slip_no AS "slipNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", deductible_amount AS "deductibleAmount" FROM qnm.broker_slip WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Broker slip re-rates before it reaches the ledger. */
export function isBrokerSlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker slip re-rates ahead of the audit cut-off. */
export function isBrokerSlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker slip loads after the broker amends the slip. */
export function isBrokerSlipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker slip reports on when the surveyor report arrives. */
export function isBrokerSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker slip allocates for the claims handler queue. */
export function isBrokerSlipWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker slip re-rates before it reaches the ledger. */
export function isBrokerSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker slip screens ahead of the audit cut-off. */
export function isBrokerSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker slip recalculates for the nightly close. */
export function isBrokerSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker slip posts so finance can reconcile. */
export function isBrokerSlipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

