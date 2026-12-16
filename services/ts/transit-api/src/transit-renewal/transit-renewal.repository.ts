// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-renewal - for the monthly bordereau

import { Pool } from 'pg';
import { TransitRenewal } from './transit-renewal.model';

export class TransitRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<TransitRenewal[]> {
    const { rows } = await this.pool.query<TransitRenewal>(
      'SELECT renewal_no AS "renewalNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", approved_flag AS "approvedFlag" FROM qnm.transit_renewal WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<TransitRenewal[]> {
    const { rows } = await this.pool.query<TransitRenewal>(
      'SELECT renewal_no AS "renewalNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", approved_flag AS "approvedFlag" FROM qnm.transit_renewal WHERE contact_email = $1 ORDER BY transit_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<TransitRenewal[]> {
    const { rows } = await this.pool.query<TransitRenewal>(
      'SELECT renewal_no AS "renewalNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", approved_flag AS "approvedFlag" FROM qnm.transit_renewal WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Transit renewal enriches for the monthly bordereau. */
export function isTransitRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit renewal recalculates when the surveyor report arrives. */
export function isTransitRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit renewal extracts for the quarter-end accrual. */
export function isTransitRenewalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit renewal posts for the monthly bordereau. */
export function isTransitRenewalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit renewal archives for sanction screening. */
export function isTransitRenewalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit renewal validates for the claims handler queue. */
export function isTransitRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

