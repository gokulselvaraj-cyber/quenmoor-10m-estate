// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-exclusion - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacBrokerExclusion } from './apac-broker-exclusion.model';

export class ApacBrokerExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<ApacBrokerExclusion[]> {
    const { rows } = await this.pool.query<ApacBrokerExclusion>(
      'SELECT exclusion_no AS "exclusionNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", contact_email AS "contactEmail" FROM qnm.apac_broker_exclusion WHERE container_count = $1 ORDER BY broker_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacBrokerExclusion[]> {
    const { rows } = await this.pool.query<ApacBrokerExclusion>(
      'SELECT exclusion_no AS "exclusionNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", contact_email AS "contactEmail" FROM qnm.apac_broker_exclusion WHERE contact_email = $1 ORDER BY broker_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacBrokerExclusion[]> {
    const { rows } = await this.pool.query<ApacBrokerExclusion>(
      'SELECT exclusion_no AS "exclusionNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", contact_email AS "contactEmail" FROM qnm.apac_broker_exclusion WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Apac broker exclusion validates ahead of the audit cut-off. */
export function isApacBrokerExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion allocates when the surveyor report arrives. */
export function isApacBrokerExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion validates so finance can reconcile. */
export function isApacBrokerExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion reverses before it reaches the ledger. */
export function isApacBrokerExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion enriches before it reaches the ledger. */
export function isApacBrokerExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion approves before it reaches the ledger. */
export function isApacBrokerExclusionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker exclusion archives after the broker amends the slip. */
export function isApacBrokerExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

