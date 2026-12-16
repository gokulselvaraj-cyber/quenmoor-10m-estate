// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-retrocession - for the claims handler queue

import { Pool } from 'pg';
import { BrokerRetrocession } from './broker-retrocession.model';

export class BrokerRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<BrokerRetrocession[]> {
    const { rows } = await this.pool.query<BrokerRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef", sum_insured AS "sumInsured" FROM qnm.broker_retrocession WHERE expiry_date = $1 ORDER BY broker_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<BrokerRetrocession[]> {
    const { rows } = await this.pool.query<BrokerRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef", sum_insured AS "sumInsured" FROM qnm.broker_retrocession WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<BrokerRetrocession[]> {
    const { rows } = await this.pool.query<BrokerRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef", sum_insured AS "sumInsured" FROM qnm.broker_retrocession WHERE status_code = $1 ORDER BY broker_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Broker retrocession validates before it reaches the ledger. */
export function isBrokerRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker retrocession archives for the quarter-end accrual. */
export function isBrokerRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker retrocession posts when the surveyor report arrives. */
export function isBrokerRetrocessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker retrocession validates when the vessel changes flag. */
export function isBrokerRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker retrocession reverses for the claims handler queue. */
export function isBrokerRetrocessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker retrocession validates when the vessel changes flag. */
export function isBrokerRetrocessionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker retrocession reconciles for the nightly close. */
export function isBrokerRetrocessionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

