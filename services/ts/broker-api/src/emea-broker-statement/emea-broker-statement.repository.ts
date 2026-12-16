// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-statement - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaBrokerStatement } from './emea-broker-statement.model';

export class EmeaBrokerStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<EmeaBrokerStatement[]> {
    const { rows } = await this.pool.query<EmeaBrokerStatement>(
      'SELECT statement_no AS "statementNo", broker_ref AS "brokerRef", remarks AS "remarks", voyage_ref AS "voyageRef" FROM qnm.emea_broker_statement WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByVesselName2(vesselName: string): Promise<EmeaBrokerStatement[]> {
    const { rows } = await this.pool.query<EmeaBrokerStatement>(
      'SELECT statement_no AS "statementNo", broker_ref AS "brokerRef", remarks AS "remarks", voyage_ref AS "voyageRef" FROM qnm.emea_broker_statement WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaBrokerStatement[]> {
    const { rows } = await this.pool.query<EmeaBrokerStatement>(
      'SELECT statement_no AS "statementNo", broker_ref AS "brokerRef", remarks AS "remarks", voyage_ref AS "voyageRef" FROM qnm.emea_broker_statement WHERE quantity = $1 ORDER BY broker_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Emea broker statement recalculates for sanction screening. */
export function isEmeaBrokerStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker statement loads once the treaty year rolls over. */
export function isEmeaBrokerStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker statement re-rates ahead of the audit cut-off. */
export function isEmeaBrokerStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker statement approves so finance can reconcile. */
export function isEmeaBrokerStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

