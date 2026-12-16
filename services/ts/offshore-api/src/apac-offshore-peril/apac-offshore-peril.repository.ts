// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-peril - when the vessel changes flag

import { Pool } from 'pg';
import { ApacOffshorePeril } from './apac-offshore-peril.model';

export class ApacOffshorePerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<ApacOffshorePeril[]> {
    const { rows } = await this.pool.query<ApacOffshorePeril>(
      'SELECT peril_no AS "perilNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", surveyor_ref AS "surveyorRef" FROM qnm.apac_offshore_peril WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacOffshorePeril[]> {
    const { rows } = await this.pool.query<ApacOffshorePeril>(
      'SELECT peril_no AS "perilNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", surveyor_ref AS "surveyorRef" FROM qnm.apac_offshore_peril WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByOffshoreRef2(offshoreRef: string): Promise<ApacOffshorePeril[]> {
    const { rows } = await this.pool.query<ApacOffshorePeril>(
      'SELECT peril_no AS "perilNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", surveyor_ref AS "surveyorRef" FROM qnm.apac_offshore_peril WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

}

/** Apac offshore peril screens ahead of the audit cut-off. */
export function isApacOffshorePerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore peril extracts so finance can reconcile. */
export function isApacOffshorePerilWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore peril recalculates when the vessel changes flag. */
export function isApacOffshorePerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore peril approves after the broker amends the slip. */
export function isApacOffshorePerilWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore peril re-rates when the vessel changes flag. */
export function isApacOffshorePerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore peril reports on for sanction screening. */
export function isApacOffshorePerilWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

