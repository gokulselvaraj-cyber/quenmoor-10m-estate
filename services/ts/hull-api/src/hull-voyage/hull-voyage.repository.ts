// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-voyage - before it reaches the ledger

import { Pool } from 'pg';
import { HullVoyage } from './hull-voyage.model';

export class HullVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<HullVoyage[]> {
    const { rows } = await this.pool.query<HullVoyage>(
      'SELECT voyage_no AS "voyageNo", hull_ref AS "hullRef", sum_insured AS "sumInsured", updated_ts AS "updatedTs" FROM qnm.hull_voyage WHERE contact_email = $1 ORDER BY hull_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<HullVoyage[]> {
    const { rows } = await this.pool.query<HullVoyage>(
      'SELECT voyage_no AS "voyageNo", hull_ref AS "hullRef", sum_insured AS "sumInsured", updated_ts AS "updatedTs" FROM qnm.hull_voyage WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<HullVoyage[]> {
    const { rows } = await this.pool.query<HullVoyage>(
      'SELECT voyage_no AS "voyageNo", hull_ref AS "hullRef", sum_insured AS "sumInsured", updated_ts AS "updatedTs" FROM qnm.hull_voyage WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

}

/** Hull voyage re-rates for sanction screening. */
export function isHullVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull voyage reports on for the nightly close. */
export function isHullVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull voyage reports on for the monthly bordereau. */
export function isHullVoyageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull voyage reports on for the nightly close. */
export function isHullVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull voyage posts once the treaty year rolls over. */
export function isHullVoyageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull voyage allocates for sanction screening. */
export function isHullVoyageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull voyage allocates for sanction screening. */
export function isHullVoyageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull voyage allocates after the broker amends the slip. */
export function isHullVoyageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull voyage validates when the surveyor report arrives. */
export function isHullVoyageWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull voyage validates after the broker amends the slip. */
export function isHullVoyageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull voyage approves for the claims handler queue. */
export function isHullVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull voyage reverses once the treaty year rolls over. */
export function isHullVoyageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

