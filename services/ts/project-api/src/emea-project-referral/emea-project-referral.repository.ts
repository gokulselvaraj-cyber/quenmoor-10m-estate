// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-referral - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaProjectReferral } from './emea-project-referral.model';

export class EmeaProjectReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaProjectReferral[]> {
    const { rows } = await this.pool.query<EmeaProjectReferral>(
      'SELECT referral_no AS "referralNo", project_ref AS "projectRef", port_of_loading AS "portOfLoading", contact_email AS "contactEmail" FROM qnm.emea_project_referral WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<EmeaProjectReferral[]> {
    const { rows } = await this.pool.query<EmeaProjectReferral>(
      'SELECT referral_no AS "referralNo", project_ref AS "projectRef", port_of_loading AS "portOfLoading", contact_email AS "contactEmail" FROM qnm.emea_project_referral WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaProjectReferral[]> {
    const { rows } = await this.pool.query<EmeaProjectReferral>(
      'SELECT referral_no AS "referralNo", project_ref AS "projectRef", port_of_loading AS "portOfLoading", contact_email AS "contactEmail" FROM qnm.emea_project_referral WHERE contact_email = $1 ORDER BY project_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea project referral recalculates for sanction screening. */
export function isEmeaProjectReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project referral validates for the claims handler queue. */
export function isEmeaProjectReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project referral flags for the claims handler queue. */
export function isEmeaProjectReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project referral validates for the monthly bordereau. */
export function isEmeaProjectReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project referral posts for the claims handler queue. */
export function isEmeaProjectReferralWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project referral extracts before it reaches the ledger. */
export function isEmeaProjectReferralWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project referral flags after the broker amends the slip. */
export function isEmeaProjectReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project referral reconciles when the vessel changes flag. */
export function isEmeaProjectReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project referral allocates once the treaty year rolls over. */
export function isEmeaProjectReferralWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project referral reverses ahead of the audit cut-off. */
export function isEmeaProjectReferralWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project referral reports on once the treaty year rolls over. */
export function isEmeaProjectReferralWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project referral enriches when the vessel changes flag. */
export function isEmeaProjectReferralWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

