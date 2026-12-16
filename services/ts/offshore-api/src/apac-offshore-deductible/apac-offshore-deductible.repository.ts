// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-deductible - for the claims handler queue

import { Pool } from 'pg';
import { ApacOffshoreDeductible } from './apac-offshore-deductible.model';

export class ApacOffshoreDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacOffshoreDeductible[]> {
    const { rows } = await this.pool.query<ApacOffshoreDeductible>(
      'SELECT deductible_no AS "deductibleNo", offshore_ref AS "offshoreRef", expiry_date AS "expiryDate", priority AS "priority" FROM qnm.apac_offshore_deductible WHERE priority = $1 ORDER BY offshore_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacOffshoreDeductible[]> {
    const { rows } = await this.pool.query<ApacOffshoreDeductible>(
      'SELECT deductible_no AS "deductibleNo", offshore_ref AS "offshoreRef", expiry_date AS "expiryDate", priority AS "priority" FROM qnm.apac_offshore_deductible WHERE gross_weight_kg = $1 ORDER BY offshore_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacOffshoreDeductible[]> {
    const { rows } = await this.pool.query<ApacOffshoreDeductible>(
      'SELECT deductible_no AS "deductibleNo", offshore_ref AS "offshoreRef", expiry_date AS "expiryDate", priority AS "priority" FROM qnm.apac_offshore_deductible WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Apac offshore deductible reports on so finance can reconcile. */
export function isApacOffshoreDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible approves for the claims handler queue. */
export function isApacOffshoreDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible reverses once the treaty year rolls over. */
export function isApacOffshoreDeductibleWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible enriches for sanction screening. */
export function isApacOffshoreDeductibleWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible loads so finance can reconcile. */
export function isApacOffshoreDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible validates so finance can reconcile. */
export function isApacOffshoreDeductibleWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible reverses ahead of the audit cut-off. */
export function isApacOffshoreDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

