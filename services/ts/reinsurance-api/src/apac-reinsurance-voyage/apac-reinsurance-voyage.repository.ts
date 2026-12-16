// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-voyage - when the vessel changes flag

import { Pool } from 'pg';
import { ApacReinsuranceVoyage } from './apac-reinsurance-voyage.model';

export class ApacReinsuranceVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ApacReinsuranceVoyage[]> {
    const { rows } = await this.pool.query<ApacReinsuranceVoyage>(
      'SELECT voyage_no AS "voyageNo", reinsurance_ref AS "reinsuranceRef", surveyor_ref AS "surveyorRef", created_by AS "createdBy" FROM qnm.apac_reinsurance_voyage WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacReinsuranceVoyage[]> {
    const { rows } = await this.pool.query<ApacReinsuranceVoyage>(
      'SELECT voyage_no AS "voyageNo", reinsurance_ref AS "reinsuranceRef", surveyor_ref AS "surveyorRef", created_by AS "createdBy" FROM qnm.apac_reinsurance_voyage WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ApacReinsuranceVoyage[]> {
    const { rows } = await this.pool.query<ApacReinsuranceVoyage>(
      'SELECT voyage_no AS "voyageNo", reinsurance_ref AS "reinsuranceRef", surveyor_ref AS "surveyorRef", created_by AS "createdBy" FROM qnm.apac_reinsurance_voyage WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

}

/** Apac reinsurance voyage validates for the claims handler queue. */
export function isApacReinsuranceVoyageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage reconciles when the surveyor report arrives. */
export function isApacReinsuranceVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

