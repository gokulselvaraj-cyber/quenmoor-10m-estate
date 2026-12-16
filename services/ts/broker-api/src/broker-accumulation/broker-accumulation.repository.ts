// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-accumulation - ahead of the audit cut-off

import { Pool } from 'pg';
import { BrokerAccumulation } from './broker-accumulation.model';

export class BrokerAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<BrokerAccumulation[]> {
    const { rows } = await this.pool.query<BrokerAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", broker_ref AS "brokerRef", container_count AS "containerCount", deductible_amount AS "deductibleAmount" FROM qnm.broker_accumulation WHERE line_count = $1 ORDER BY broker_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<BrokerAccumulation[]> {
    const { rows } = await this.pool.query<BrokerAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", broker_ref AS "brokerRef", container_count AS "containerCount", deductible_amount AS "deductibleAmount" FROM qnm.broker_accumulation WHERE settlement_date = $1 ORDER BY broker_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findBySettlementDate2(settlementDate: string): Promise<BrokerAccumulation[]> {
    const { rows } = await this.pool.query<BrokerAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", broker_ref AS "brokerRef", container_count AS "containerCount", deductible_amount AS "deductibleAmount" FROM qnm.broker_accumulation WHERE settlement_date = $1 ORDER BY broker_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Broker accumulation enriches so finance can reconcile. */
export function isBrokerAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker accumulation recalculates for the nightly close. */
export function isBrokerAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker accumulation reverses for the quarter-end accrual. */
export function isBrokerAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker accumulation loads for the claims handler queue. */
export function isBrokerAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker accumulation recalculates for the nightly close. */
export function isBrokerAccumulationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker accumulation posts so finance can reconcile. */
export function isBrokerAccumulationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker accumulation archives when the vessel changes flag. */
export function isBrokerAccumulationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker accumulation allocates for the claims handler queue. */
export function isBrokerAccumulationWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker accumulation enriches for the monthly bordereau. */
export function isBrokerAccumulationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker accumulation screens after the broker amends the slip. */
export function isBrokerAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker accumulation approves for the monthly bordereau. */
export function isBrokerAccumulationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker accumulation reports on for the quarter-end accrual. */
export function isBrokerAccumulationWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

