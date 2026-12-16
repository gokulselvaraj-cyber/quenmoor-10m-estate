// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-premium - for the nightly close

import { Pool } from 'pg';
import { MarinePremium } from './marine-premium.model';

export class MarinePremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<MarinePremium[]> {
    const { rows } = await this.pool.query<MarinePremium>(
      'SELECT premium_no AS "premiumNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", gross_amount AS "grossAmount" FROM qnm.marine_premium WHERE expiry_date = $1 ORDER BY marine_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<MarinePremium[]> {
    const { rows } = await this.pool.query<MarinePremium>(
      'SELECT premium_no AS "premiumNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", gross_amount AS "grossAmount" FROM qnm.marine_premium WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<MarinePremium[]> {
    const { rows } = await this.pool.query<MarinePremium>(
      'SELECT premium_no AS "premiumNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", gross_amount AS "grossAmount" FROM qnm.marine_premium WHERE country_code = $1 ORDER BY marine_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Marine premium re-rates for the nightly close. */
export function isMarinePremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine premium posts for the nightly close. */
export function isMarinePremiumWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

