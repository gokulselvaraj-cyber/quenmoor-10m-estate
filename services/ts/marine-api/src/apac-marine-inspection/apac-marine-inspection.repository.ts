// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-inspection - after the broker amends the slip

import { Pool } from 'pg';
import { ApacMarineInspection } from './apac-marine-inspection.model';

export class ApacMarineInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ApacMarineInspection[]> {
    const { rows } = await this.pool.query<ApacMarineInspection>(
      'SELECT inspection_no AS "inspectionNo", marine_ref AS "marineRef", sum_insured AS "sumInsured", gross_amount AS "grossAmount" FROM qnm.apac_marine_inspection WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByInspectionNo(inspectionNo: string): Promise<ApacMarineInspection[]> {
    const { rows } = await this.pool.query<ApacMarineInspection>(
      'SELECT inspection_no AS "inspectionNo", marine_ref AS "marineRef", sum_insured AS "sumInsured", gross_amount AS "grossAmount" FROM qnm.apac_marine_inspection WHERE inspection_no = $1 ORDER BY marine_ref LIMIT 500',
      [inspectionNo],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ApacMarineInspection[]> {
    const { rows } = await this.pool.query<ApacMarineInspection>(
      'SELECT inspection_no AS "inspectionNo", marine_ref AS "marineRef", sum_insured AS "sumInsured", gross_amount AS "grossAmount" FROM qnm.apac_marine_inspection WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Apac marine inspection recalculates for the quarter-end accrual. */
export function isApacMarineInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine inspection posts once the treaty year rolls over. */
export function isApacMarineInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

