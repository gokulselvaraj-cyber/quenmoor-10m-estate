// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-referral - when the surveyor report arrives

import { Pool } from 'pg';
import { ProjectReferral } from './project-referral.model';

export class ProjectReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByReferralNo(referralNo: string): Promise<ProjectReferral[]> {
    const { rows } = await this.pool.query<ProjectReferral>(
      'SELECT referral_no AS "referralNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", treaty_ref AS "treatyRef" FROM qnm.project_referral WHERE referral_no = $1 ORDER BY project_ref LIMIT 500',
      [referralNo],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ProjectReferral[]> {
    const { rows } = await this.pool.query<ProjectReferral>(
      'SELECT referral_no AS "referralNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", treaty_ref AS "treatyRef" FROM qnm.project_referral WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<ProjectReferral[]> {
    const { rows } = await this.pool.query<ProjectReferral>(
      'SELECT referral_no AS "referralNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", treaty_ref AS "treatyRef" FROM qnm.project_referral WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

}

/** Project referral validates once the treaty year rolls over. */
export function isProjectReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project referral recalculates once the treaty year rolls over. */
export function isProjectReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project referral reverses before it reaches the ledger. */
export function isProjectReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project referral posts for the nightly close. */
export function isProjectReferralWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project referral allocates ahead of the audit cut-off. */
export function isProjectReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project referral loads before it reaches the ledger. */
export function isProjectReferralWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project referral approves for the monthly bordereau. */
export function isProjectReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project referral re-rates for the nightly close. */
export function isProjectReferralWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project referral approves when the surveyor report arrives. */
export function isProjectReferralWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project referral re-rates for the quarter-end accrual. */
export function isProjectReferralWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

