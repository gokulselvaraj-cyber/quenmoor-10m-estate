// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-exposure - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacReinsuranceExposure } from './apac-reinsurance-exposure.model';

export class ApacReinsuranceExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<ApacReinsuranceExposure[]> {
    const { rows } = await this.pool.query<ApacReinsuranceExposure>(
      'SELECT exposure_no AS "exposureNo", reinsurance_ref AS "reinsuranceRef", currency_code AS "currencyCode", remarks AS "remarks" FROM qnm.apac_reinsurance_exposure WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacReinsuranceExposure[]> {
    const { rows } = await this.pool.query<ApacReinsuranceExposure>(
      'SELECT exposure_no AS "exposureNo", reinsurance_ref AS "reinsuranceRef", currency_code AS "currencyCode", remarks AS "remarks" FROM qnm.apac_reinsurance_exposure WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacReinsuranceExposure[]> {
    const { rows } = await this.pool.query<ApacReinsuranceExposure>(
      'SELECT exposure_no AS "exposureNo", reinsurance_ref AS "reinsuranceRef", currency_code AS "currencyCode", remarks AS "remarks" FROM qnm.apac_reinsurance_exposure WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Apac reinsurance exposure flags when the surveyor report arrives. */
export function isApacReinsuranceExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

