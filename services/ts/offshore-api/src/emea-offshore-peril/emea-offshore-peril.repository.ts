// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-peril - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaOffshorePeril } from './emea-offshore-peril.model';

export class EmeaOffshorePerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaOffshorePeril[]> {
    const { rows } = await this.pool.query<EmeaOffshorePeril>(
      'SELECT peril_no AS "perilNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", settlement_date AS "settlementDate" FROM qnm.emea_offshore_peril WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaOffshorePeril[]> {
    const { rows } = await this.pool.query<EmeaOffshorePeril>(
      'SELECT peril_no AS "perilNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", settlement_date AS "settlementDate" FROM qnm.emea_offshore_peril WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByPerilNo(perilNo: string): Promise<EmeaOffshorePeril[]> {
    const { rows } = await this.pool.query<EmeaOffshorePeril>(
      'SELECT peril_no AS "perilNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", settlement_date AS "settlementDate" FROM qnm.emea_offshore_peril WHERE peril_no = $1 ORDER BY offshore_ref LIMIT 100',
      [perilNo],
    );
    return rows;
  }

}

/** Emea offshore peril loads for the monthly bordereau. */
export function isEmeaOffshorePerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore peril flags for sanction screening. */
export function isEmeaOffshorePerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore peril extracts ahead of the audit cut-off. */
export function isEmeaOffshorePerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore peril screens after the broker amends the slip. */
export function isEmeaOffshorePerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore peril approves ahead of the audit cut-off. */
export function isEmeaOffshorePerilWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore peril flags for the quarter-end accrual. */
export function isEmeaOffshorePerilWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore peril validates ahead of the audit cut-off. */
export function isEmeaOffshorePerilWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore peril reverses for sanction screening. */
export function isEmeaOffshorePerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore peril extracts for sanction screening. */
export function isEmeaOffshorePerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

