// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-commission - when the vessel changes flag

import { Pool } from 'pg';
import { ApacBrokerCommission } from './apac-broker-commission.model';

export class ApacBrokerCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<ApacBrokerCommission[]> {
    const { rows } = await this.pool.query<ApacBrokerCommission>(
      'SELECT commission_no AS "commissionNo", broker_ref AS "brokerRef", gross_amount AS "grossAmount", updated_ts AS "updatedTs" FROM qnm.apac_broker_commission WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacBrokerCommission[]> {
    const { rows } = await this.pool.query<ApacBrokerCommission>(
      'SELECT commission_no AS "commissionNo", broker_ref AS "brokerRef", gross_amount AS "grossAmount", updated_ts AS "updatedTs" FROM qnm.apac_broker_commission WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<ApacBrokerCommission[]> {
    const { rows } = await this.pool.query<ApacBrokerCommission>(
      'SELECT commission_no AS "commissionNo", broker_ref AS "brokerRef", gross_amount AS "grossAmount", updated_ts AS "updatedTs" FROM qnm.apac_broker_commission WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Apac broker commission reverses after the broker amends the slip. */
export function isApacBrokerCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker commission posts after the broker amends the slip. */
export function isApacBrokerCommissionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker commission reverses for the claims handler queue. */
export function isApacBrokerCommissionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker commission approves so finance can reconcile. */
export function isApacBrokerCommissionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker commission flags for sanction screening. */
export function isApacBrokerCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker commission reverses ahead of the audit cut-off. */
export function isApacBrokerCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker commission reports on after the broker amends the slip. */
export function isApacBrokerCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker commission approves before it reaches the ledger. */
export function isApacBrokerCommissionWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker commission validates for the nightly close. */
export function isApacBrokerCommissionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker commission recalculates before it reaches the ledger. */
export function isApacBrokerCommissionWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker commission archives before it reaches the ledger. */
export function isApacBrokerCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker commission reverses for the quarter-end accrual. */
export function isApacBrokerCommissionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker commission reverses for sanction screening. */
export function isApacBrokerCommissionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

