// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-allocation - so finance can reconcile

import { Pool } from 'pg';
import { BrokerAllocation } from './broker-allocation.model';

export class BrokerAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<BrokerAllocation[]> {
    const { rows } = await this.pool.query<BrokerAllocation>(
      'SELECT allocation_no AS "allocationNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", surveyor_ref AS "surveyorRef" FROM qnm.broker_allocation WHERE priority = $1 ORDER BY broker_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<BrokerAllocation[]> {
    const { rows } = await this.pool.query<BrokerAllocation>(
      'SELECT allocation_no AS "allocationNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", surveyor_ref AS "surveyorRef" FROM qnm.broker_allocation WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<BrokerAllocation[]> {
    const { rows } = await this.pool.query<BrokerAllocation>(
      'SELECT allocation_no AS "allocationNo", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg", surveyor_ref AS "surveyorRef" FROM qnm.broker_allocation WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Broker allocation approves ahead of the audit cut-off. */
export function isBrokerAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker allocation archives when the vessel changes flag. */
export function isBrokerAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker allocation extracts once the treaty year rolls over. */
export function isBrokerAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker allocation allocates when the vessel changes flag. */
export function isBrokerAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker allocation flags for sanction screening. */
export function isBrokerAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker allocation posts for the claims handler queue. */
export function isBrokerAllocationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker allocation reconciles so finance can reconcile. */
export function isBrokerAllocationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker allocation allocates for the nightly close. */
export function isBrokerAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker allocation flags for the quarter-end accrual. */
export function isBrokerAllocationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker allocation reconciles so finance can reconcile. */
export function isBrokerAllocationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker allocation enriches when the surveyor report arrives. */
export function isBrokerAllocationWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

