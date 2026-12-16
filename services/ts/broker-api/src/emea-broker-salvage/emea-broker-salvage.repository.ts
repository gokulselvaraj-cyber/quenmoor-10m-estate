// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-salvage - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaBrokerSalvage } from './emea-broker-salvage.model';

export class EmeaBrokerSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaBrokerSalvage[]> {
    const { rows } = await this.pool.query<EmeaBrokerSalvage>(
      'SELECT salvage_no AS "salvageNo", broker_ref AS "brokerRef", voyage_ref AS "voyageRef", gross_amount AS "grossAmount" FROM qnm.emea_broker_salvage WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaBrokerSalvage[]> {
    const { rows } = await this.pool.query<EmeaBrokerSalvage>(
      'SELECT salvage_no AS "salvageNo", broker_ref AS "brokerRef", voyage_ref AS "voyageRef", gross_amount AS "grossAmount" FROM qnm.emea_broker_salvage WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByDeductibleAmount2(deductibleAmount: number): Promise<EmeaBrokerSalvage[]> {
    const { rows } = await this.pool.query<EmeaBrokerSalvage>(
      'SELECT salvage_no AS "salvageNo", broker_ref AS "brokerRef", voyage_ref AS "voyageRef", gross_amount AS "grossAmount" FROM qnm.emea_broker_salvage WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea broker salvage flags once the treaty year rolls over. */
export function isEmeaBrokerSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker salvage approves for the quarter-end accrual. */
export function isEmeaBrokerSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker salvage flags ahead of the audit cut-off. */
export function isEmeaBrokerSalvageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker salvage loads for the quarter-end accrual. */
export function isEmeaBrokerSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker salvage reverses for the quarter-end accrual. */
export function isEmeaBrokerSalvageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker salvage screens before it reaches the ledger. */
export function isEmeaBrokerSalvageWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

