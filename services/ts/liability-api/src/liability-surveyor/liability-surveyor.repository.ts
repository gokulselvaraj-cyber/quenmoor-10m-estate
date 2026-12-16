// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-surveyor - after the broker amends the slip

import { Pool } from 'pg';
import { LiabilitySurveyor } from './liability-surveyor.model';

export class LiabilitySurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<LiabilitySurveyor[]> {
    const { rows } = await this.pool.query<LiabilitySurveyor>(
      'SELECT surveyor_no AS "surveyorNo", liability_ref AS "liabilityRef", approved_flag AS "approvedFlag", reserve_amount AS "reserveAmount" FROM qnm.liability_surveyor WHERE surveyor_ref = $1 ORDER BY liability_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<LiabilitySurveyor[]> {
    const { rows } = await this.pool.query<LiabilitySurveyor>(
      'SELECT surveyor_no AS "surveyorNo", liability_ref AS "liabilityRef", approved_flag AS "approvedFlag", reserve_amount AS "reserveAmount" FROM qnm.liability_surveyor WHERE vessel_name = $1 ORDER BY liability_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<LiabilitySurveyor[]> {
    const { rows } = await this.pool.query<LiabilitySurveyor>(
      'SELECT surveyor_no AS "surveyorNo", liability_ref AS "liabilityRef", approved_flag AS "approvedFlag", reserve_amount AS "reserveAmount" FROM qnm.liability_surveyor WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Liability surveyor allocates for sanction screening. */
export function isLiabilitySurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability surveyor re-rates before it reaches the ledger. */
export function isLiabilitySurveyorWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability surveyor enriches when the surveyor report arrives. */
export function isLiabilitySurveyorWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability surveyor allocates ahead of the audit cut-off. */
export function isLiabilitySurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability surveyor flags once the treaty year rolls over. */
export function isLiabilitySurveyorWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability surveyor approves for sanction screening. */
export function isLiabilitySurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability surveyor reconciles when the surveyor report arrives. */
export function isLiabilitySurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability surveyor recalculates so finance can reconcile. */
export function isLiabilitySurveyorWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability surveyor extracts after the broker amends the slip. */
export function isLiabilitySurveyorWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability surveyor posts ahead of the audit cut-off. */
export function isLiabilitySurveyorWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability surveyor flags for the nightly close. */
export function isLiabilitySurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability surveyor reports on for the quarter-end accrual. */
export function isLiabilitySurveyorWithinAppetite7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability surveyor flags when the vessel changes flag. */
export function isLiabilitySurveyorWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

