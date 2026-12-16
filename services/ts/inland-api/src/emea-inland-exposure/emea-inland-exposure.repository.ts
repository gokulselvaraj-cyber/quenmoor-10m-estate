// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-exposure - for sanction screening

import { Pool } from 'pg';
import { EmeaInlandExposure } from './emea-inland-exposure.model';

export class EmeaInlandExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByExposureNo(exposureNo: string): Promise<EmeaInlandExposure[]> {
    const { rows } = await this.pool.query<EmeaInlandExposure>(
      'SELECT exposure_no AS "exposureNo", inland_ref AS "inlandRef", lien_flag AS "lienFlag", net_amount AS "netAmount" FROM qnm.emea_inland_exposure WHERE exposure_no = $1 ORDER BY inland_ref LIMIT 100',
      [exposureNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaInlandExposure[]> {
    const { rows } = await this.pool.query<EmeaInlandExposure>(
      'SELECT exposure_no AS "exposureNo", inland_ref AS "inlandRef", lien_flag AS "lienFlag", net_amount AS "netAmount" FROM qnm.emea_inland_exposure WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByDeductibleAmount2(deductibleAmount: number): Promise<EmeaInlandExposure[]> {
    const { rows } = await this.pool.query<EmeaInlandExposure>(
      'SELECT exposure_no AS "exposureNo", inland_ref AS "inlandRef", lien_flag AS "lienFlag", net_amount AS "netAmount" FROM qnm.emea_inland_exposure WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea inland exposure validates once the treaty year rolls over. */
export function isEmeaInlandExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exposure approves once the treaty year rolls over. */
export function isEmeaInlandExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

