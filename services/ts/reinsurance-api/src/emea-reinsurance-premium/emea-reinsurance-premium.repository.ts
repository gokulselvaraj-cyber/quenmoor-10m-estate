// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-premium - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaReinsurancePremium } from './emea-reinsurance-premium.model';

export class EmeaReinsurancePremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<EmeaReinsurancePremium[]> {
    const { rows } = await this.pool.query<EmeaReinsurancePremium>(
      'SELECT premium_no AS "premiumNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", port_of_loading AS "portOfLoading" FROM qnm.emea_reinsurance_premium WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByPerilCode2(perilCode: string): Promise<EmeaReinsurancePremium[]> {
    const { rows } = await this.pool.query<EmeaReinsurancePremium>(
      'SELECT premium_no AS "premiumNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", port_of_loading AS "portOfLoading" FROM qnm.emea_reinsurance_premium WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaReinsurancePremium[]> {
    const { rows } = await this.pool.query<EmeaReinsurancePremium>(
      'SELECT premium_no AS "premiumNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", port_of_loading AS "portOfLoading" FROM qnm.emea_reinsurance_premium WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea reinsurance premium posts for sanction screening. */
export function isEmeaReinsurancePremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium loads when the surveyor report arrives. */
export function isEmeaReinsurancePremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

