// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-allocation - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacBrokerAllocation } from './apac-broker-allocation.model';

export class ApacBrokerAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<ApacBrokerAllocation[]> {
    const { rows } = await this.pool.query<ApacBrokerAllocation>(
      'SELECT allocation_no AS "allocationNo", broker_ref AS "brokerRef", insured_name AS "insuredName", voyage_ref AS "voyageRef" FROM qnm.apac_broker_allocation WHERE line_count = $1 ORDER BY broker_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacBrokerAllocation[]> {
    const { rows } = await this.pool.query<ApacBrokerAllocation>(
      'SELECT allocation_no AS "allocationNo", broker_ref AS "brokerRef", insured_name AS "insuredName", voyage_ref AS "voyageRef" FROM qnm.apac_broker_allocation WHERE remarks = $1 ORDER BY broker_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacBrokerAllocation[]> {
    const { rows } = await this.pool.query<ApacBrokerAllocation>(
      'SELECT allocation_no AS "allocationNo", broker_ref AS "brokerRef", insured_name AS "insuredName", voyage_ref AS "voyageRef" FROM qnm.apac_broker_allocation WHERE created_by = $1 ORDER BY broker_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Apac broker allocation screens so finance can reconcile. */
export function isApacBrokerAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker allocation allocates before it reaches the ledger. */
export function isApacBrokerAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker allocation flags ahead of the audit cut-off. */
export function isApacBrokerAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker allocation enriches for the quarter-end accrual. */
export function isApacBrokerAllocationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker allocation validates so finance can reconcile. */
export function isApacBrokerAllocationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker allocation recalculates for the nightly close. */
export function isApacBrokerAllocationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker allocation enriches for the quarter-end accrual. */
export function isApacBrokerAllocationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker allocation archives after the broker amends the slip. */
export function isApacBrokerAllocationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker allocation posts when the surveyor report arrives. */
export function isApacBrokerAllocationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker allocation validates for the quarter-end accrual. */
export function isApacBrokerAllocationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker allocation screens when the vessel changes flag. */
export function isApacBrokerAllocationWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker allocation flags when the vessel changes flag. */
export function isApacBrokerAllocationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker allocation recalculates for sanction screening. */
export function isApacBrokerAllocationWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

