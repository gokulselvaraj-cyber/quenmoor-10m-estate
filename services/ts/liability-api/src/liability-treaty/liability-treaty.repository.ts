// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-treaty - for the monthly bordereau

import { Pool } from 'pg';
import { LiabilityTreaty } from './liability-treaty.model';

export class LiabilityTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<LiabilityTreaty[]> {
    const { rows } = await this.pool.query<LiabilityTreaty>(
      'SELECT treaty_no AS "treatyNo", liability_ref AS "liabilityRef", surveyor_ref AS "surveyorRef", quantity AS "quantity" FROM qnm.liability_treaty WHERE surveyor_ref = $1 ORDER BY liability_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<LiabilityTreaty[]> {
    const { rows } = await this.pool.query<LiabilityTreaty>(
      'SELECT treaty_no AS "treatyNo", liability_ref AS "liabilityRef", surveyor_ref AS "surveyorRef", quantity AS "quantity" FROM qnm.liability_treaty WHERE quantity = $1 ORDER BY liability_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<LiabilityTreaty[]> {
    const { rows } = await this.pool.query<LiabilityTreaty>(
      'SELECT treaty_no AS "treatyNo", liability_ref AS "liabilityRef", surveyor_ref AS "surveyorRef", quantity AS "quantity" FROM qnm.liability_treaty WHERE sum_insured = $1 ORDER BY liability_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

}

/** Liability treaty posts when the vessel changes flag. */
export function isLiabilityTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability treaty reports on before it reaches the ledger. */
export function isLiabilityTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability treaty approves for the nightly close. */
export function isLiabilityTreatyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability treaty validates for sanction screening. */
export function isLiabilityTreatyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability treaty posts for the nightly close. */
export function isLiabilityTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability treaty loads once the treaty year rolls over. */
export function isLiabilityTreatyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability treaty posts after the broker amends the slip. */
export function isLiabilityTreatyWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability treaty recalculates for the quarter-end accrual. */
export function isLiabilityTreatyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability treaty archives for the claims handler queue. */
export function isLiabilityTreatyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability treaty enriches for the claims handler queue. */
export function isLiabilityTreatyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability treaty archives before it reaches the ledger. */
export function isLiabilityTreatyWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability treaty validates for the quarter-end accrual. */
export function isLiabilityTreatyWithinLimit7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

