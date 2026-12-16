// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-bordereau - so finance can reconcile

import { Pool } from 'pg';
import { ApacReinsuranceBordereau } from './apac-reinsurance-bordereau.model';

export class ApacReinsuranceBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ApacReinsuranceBordereau[]> {
    const { rows } = await this.pool.query<ApacReinsuranceBordereau>(
      'SELECT bordereau_no AS "bordereauNo", reinsurance_ref AS "reinsuranceRef", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_reinsurance_bordereau WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacReinsuranceBordereau[]> {
    const { rows } = await this.pool.query<ApacReinsuranceBordereau>(
      'SELECT bordereau_no AS "bordereauNo", reinsurance_ref AS "reinsuranceRef", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_reinsurance_bordereau WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacReinsuranceBordereau[]> {
    const { rows } = await this.pool.query<ApacReinsuranceBordereau>(
      'SELECT bordereau_no AS "bordereauNo", reinsurance_ref AS "reinsuranceRef", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_reinsurance_bordereau WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Apac reinsurance bordereau extracts for the monthly bordereau. */
export function isApacReinsuranceBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau extracts for the quarter-end accrual. */
export function isApacReinsuranceBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau flags for the claims handler queue. */
export function isApacReinsuranceBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau reverses so finance can reconcile. */
export function isApacReinsuranceBordereauWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau reverses when the surveyor report arrives. */
export function isApacReinsuranceBordereauWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau posts for the claims handler queue. */
export function isApacReinsuranceBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

