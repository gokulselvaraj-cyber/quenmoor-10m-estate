// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-surveyor - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacLiabilitySurveyor } from './apac-liability-surveyor.model';

export class ApacLiabilitySurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<ApacLiabilitySurveyor[]> {
    const { rows } = await this.pool.query<ApacLiabilitySurveyor>(
      'SELECT surveyor_no AS "surveyorNo", liability_ref AS "liabilityRef", priority AS "priority", reserve_amount AS "reserveAmount" FROM qnm.apac_liability_surveyor WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacLiabilitySurveyor[]> {
    const { rows } = await this.pool.query<ApacLiabilitySurveyor>(
      'SELECT surveyor_no AS "surveyorNo", liability_ref AS "liabilityRef", priority AS "priority", reserve_amount AS "reserveAmount" FROM qnm.apac_liability_surveyor WHERE priority = $1 ORDER BY liability_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacLiabilitySurveyor[]> {
    const { rows } = await this.pool.query<ApacLiabilitySurveyor>(
      'SELECT surveyor_no AS "surveyorNo", liability_ref AS "liabilityRef", priority AS "priority", reserve_amount AS "reserveAmount" FROM qnm.apac_liability_surveyor WHERE remarks = $1 ORDER BY liability_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Apac liability surveyor validates after the broker amends the slip. */
export function isApacLiabilitySurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor archives ahead of the audit cut-off. */
export function isApacLiabilitySurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor reverses for the quarter-end accrual. */
export function isApacLiabilitySurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor screens so finance can reconcile. */
export function isApacLiabilitySurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor reverses for the monthly bordereau. */
export function isApacLiabilitySurveyorWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor reverses when the vessel changes flag. */
export function isApacLiabilitySurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor enriches for the claims handler queue. */
export function isApacLiabilitySurveyorWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor approves for sanction screening. */
export function isApacLiabilitySurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

