// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-endorsement - so finance can reconcile

import { Pool } from 'pg';
import { ApacHullEndorsement } from './apac-hull-endorsement.model';

export class ApacHullEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ApacHullEndorsement[]> {
    const { rows } = await this.pool.query<ApacHullEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", hull_ref AS "hullRef", rate_pct AS "ratePct", reserve_amount AS "reserveAmount" FROM qnm.apac_hull_endorsement WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacHullEndorsement[]> {
    const { rows } = await this.pool.query<ApacHullEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", hull_ref AS "hullRef", rate_pct AS "ratePct", reserve_amount AS "reserveAmount" FROM qnm.apac_hull_endorsement WHERE net_amount = $1 ORDER BY hull_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByEndorsementNo(endorsementNo: string): Promise<ApacHullEndorsement[]> {
    const { rows } = await this.pool.query<ApacHullEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", hull_ref AS "hullRef", rate_pct AS "ratePct", reserve_amount AS "reserveAmount" FROM qnm.apac_hull_endorsement WHERE endorsement_no = $1 ORDER BY hull_ref LIMIT 500',
      [endorsementNo],
    );
    return rows;
  }

}

/** Apac hull endorsement posts for the nightly close. */
export function isApacHullEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull endorsement allocates for the claims handler queue. */
export function isApacHullEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull endorsement validates when the surveyor report arrives. */
export function isApacHullEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull endorsement approves for sanction screening. */
export function isApacHullEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull endorsement posts before it reaches the ledger. */
export function isApacHullEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull endorsement reports on for the claims handler queue. */
export function isApacHullEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull endorsement approves when the vessel changes flag. */
export function isApacHullEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

