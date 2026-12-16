// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-insured - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaBrokerInsured } from './emea-broker-insured.model';

export class EmeaBrokerInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaBrokerInsured[]> {
    const { rows } = await this.pool.query<EmeaBrokerInsured>(
      'SELECT insured_no AS "insuredNo", broker_ref AS "brokerRef", remarks AS "remarks", approved_flag AS "approvedFlag" FROM qnm.emea_broker_insured WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<EmeaBrokerInsured[]> {
    const { rows } = await this.pool.query<EmeaBrokerInsured>(
      'SELECT insured_no AS "insuredNo", broker_ref AS "brokerRef", remarks AS "remarks", approved_flag AS "approvedFlag" FROM qnm.emea_broker_insured WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaBrokerInsured[]> {
    const { rows } = await this.pool.query<EmeaBrokerInsured>(
      'SELECT insured_no AS "insuredNo", broker_ref AS "brokerRef", remarks AS "remarks", approved_flag AS "approvedFlag" FROM qnm.emea_broker_insured WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Emea broker insured approves when the vessel changes flag. */
export function isEmeaBrokerInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker insured reverses so finance can reconcile. */
export function isEmeaBrokerInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker insured approves before it reaches the ledger. */
export function isEmeaBrokerInsuredWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker insured archives for sanction screening. */
export function isEmeaBrokerInsuredWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker insured re-rates ahead of the audit cut-off. */
export function isEmeaBrokerInsuredWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker insured reverses before it reaches the ledger. */
export function isEmeaBrokerInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker insured reconciles for the quarter-end accrual. */
export function isEmeaBrokerInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

