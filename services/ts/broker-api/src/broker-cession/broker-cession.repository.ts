// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-cession - so finance can reconcile

import { Pool } from 'pg';
import { BrokerCession } from './broker-cession.model';

export class BrokerCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<BrokerCession[]> {
    const { rows } = await this.pool.query<BrokerCession>(
      'SELECT cession_no AS "cessionNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", remarks AS "remarks" FROM qnm.broker_cession WHERE peril_code = $1 ORDER BY broker_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<BrokerCession[]> {
    const { rows } = await this.pool.query<BrokerCession>(
      'SELECT cession_no AS "cessionNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", remarks AS "remarks" FROM qnm.broker_cession WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<BrokerCession[]> {
    const { rows } = await this.pool.query<BrokerCession>(
      'SELECT cession_no AS "cessionNo", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount", remarks AS "remarks" FROM qnm.broker_cession WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Broker cession enriches before it reaches the ledger. */
export function isBrokerCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker cession screens for the nightly close. */
export function isBrokerCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker cession posts so finance can reconcile. */
export function isBrokerCessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker cession enriches for the nightly close. */
export function isBrokerCessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker cession reconciles once the treaty year rolls over. */
export function isBrokerCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker cession screens after the broker amends the slip. */
export function isBrokerCessionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker cession re-rates for sanction screening. */
export function isBrokerCessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker cession extracts for the quarter-end accrual. */
export function isBrokerCessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker cession reports on ahead of the audit cut-off. */
export function isBrokerCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker cession flags after the broker amends the slip. */
export function isBrokerCessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

