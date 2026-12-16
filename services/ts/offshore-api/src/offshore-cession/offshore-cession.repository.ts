// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-cession - for the nightly close

import { Pool } from 'pg';
import { OffshoreCession } from './offshore-cession.model';

export class OffshoreCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<OffshoreCession[]> {
    const { rows } = await this.pool.query<OffshoreCession>(
      'SELECT cession_no AS "cessionNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", surveyor_ref AS "surveyorRef" FROM qnm.offshore_cession WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<OffshoreCession[]> {
    const { rows } = await this.pool.query<OffshoreCession>(
      'SELECT cession_no AS "cessionNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", surveyor_ref AS "surveyorRef" FROM qnm.offshore_cession WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<OffshoreCession[]> {
    const { rows } = await this.pool.query<OffshoreCession>(
      'SELECT cession_no AS "cessionNo", offshore_ref AS "offshoreRef", voyage_ref AS "voyageRef", surveyor_ref AS "surveyorRef" FROM qnm.offshore_cession WHERE gross_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Offshore cession reconciles for the quarter-end accrual. */
export function isOffshoreCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cession reconciles for the nightly close. */
export function isOffshoreCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cession enriches ahead of the audit cut-off. */
export function isOffshoreCessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cession reverses before it reaches the ledger. */
export function isOffshoreCessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cession screens once the treaty year rolls over. */
export function isOffshoreCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cession archives so finance can reconcile. */
export function isOffshoreCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cession flags after the broker amends the slip. */
export function isOffshoreCessionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cession recalculates for the nightly close. */
export function isOffshoreCessionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

