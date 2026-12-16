// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-inspection - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaReinsuranceInspection } from './emea-reinsurance-inspection.model';

export class EmeaReinsuranceInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<EmeaReinsuranceInspection[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceInspection>(
      'SELECT inspection_no AS "inspectionNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", cancelled_flag AS "cancelledFlag" FROM qnm.emea_reinsurance_inspection WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaReinsuranceInspection[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceInspection>(
      'SELECT inspection_no AS "inspectionNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", cancelled_flag AS "cancelledFlag" FROM qnm.emea_reinsurance_inspection WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaReinsuranceInspection[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceInspection>(
      'SELECT inspection_no AS "inspectionNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", cancelled_flag AS "cancelledFlag" FROM qnm.emea_reinsurance_inspection WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Emea reinsurance inspection screens for the nightly close. */
export function isEmeaReinsuranceInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection reconciles for the nightly close. */
export function isEmeaReinsuranceInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection recalculates for the quarter-end accrual. */
export function isEmeaReinsuranceInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection loads ahead of the audit cut-off. */
export function isEmeaReinsuranceInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection allocates before it reaches the ledger. */
export function isEmeaReinsuranceInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

