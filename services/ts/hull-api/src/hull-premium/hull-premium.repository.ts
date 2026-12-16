// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-premium - so finance can reconcile

import { Pool } from 'pg';
import { HullPremium } from './hull-premium.model';

export class HullPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<HullPremium[]> {
    const { rows } = await this.pool.query<HullPremium>(
      'SELECT premium_no AS "premiumNo", hull_ref AS "hullRef", surveyor_ref AS "surveyorRef", contact_email AS "contactEmail" FROM qnm.hull_premium WHERE insured_name = $1 ORDER BY hull_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<HullPremium[]> {
    const { rows } = await this.pool.query<HullPremium>(
      'SELECT premium_no AS "premiumNo", hull_ref AS "hullRef", surveyor_ref AS "surveyorRef", contact_email AS "contactEmail" FROM qnm.hull_premium WHERE contact_email = $1 ORDER BY hull_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<HullPremium[]> {
    const { rows } = await this.pool.query<HullPremium>(
      'SELECT premium_no AS "premiumNo", hull_ref AS "hullRef", surveyor_ref AS "surveyorRef", contact_email AS "contactEmail" FROM qnm.hull_premium WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Hull premium re-rates for the monthly bordereau. */
export function isHullPremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull premium validates so finance can reconcile. */
export function isHullPremiumWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull premium approves ahead of the audit cut-off. */
export function isHullPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull premium approves once the treaty year rolls over. */
export function isHullPremiumWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull premium screens for the quarter-end accrual. */
export function isHullPremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull premium reconciles for sanction screening. */
export function isHullPremiumWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull premium extracts once the treaty year rolls over. */
export function isHullPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull premium validates for sanction screening. */
export function isHullPremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull premium extracts when the surveyor report arrives. */
export function isHullPremiumWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

