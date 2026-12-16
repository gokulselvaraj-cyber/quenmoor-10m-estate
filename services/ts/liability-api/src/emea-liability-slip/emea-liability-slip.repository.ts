// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-slip - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaLiabilitySlip } from './emea-liability-slip.model';

export class EmeaLiabilitySlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaLiabilitySlip[]> {
    const { rows } = await this.pool.query<EmeaLiabilitySlip>(
      'SELECT slip_no AS "slipNo", liability_ref AS "liabilityRef", port_of_loading AS "portOfLoading", country_code AS "countryCode" FROM qnm.emea_liability_slip WHERE country_code = $1 ORDER BY liability_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByCountryCode2(countryCode: string): Promise<EmeaLiabilitySlip[]> {
    const { rows } = await this.pool.query<EmeaLiabilitySlip>(
      'SELECT slip_no AS "slipNo", liability_ref AS "liabilityRef", port_of_loading AS "portOfLoading", country_code AS "countryCode" FROM qnm.emea_liability_slip WHERE country_code = $1 ORDER BY liability_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaLiabilitySlip[]> {
    const { rows } = await this.pool.query<EmeaLiabilitySlip>(
      'SELECT slip_no AS "slipNo", liability_ref AS "liabilityRef", port_of_loading AS "portOfLoading", country_code AS "countryCode" FROM qnm.emea_liability_slip WHERE peril_code = $1 ORDER BY liability_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Emea liability slip reconciles when the vessel changes flag. */
export function isEmeaLiabilitySlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability slip extracts after the broker amends the slip. */
export function isEmeaLiabilitySlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability slip posts for the nightly close. */
export function isEmeaLiabilitySlipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability slip reconciles for the claims handler queue. */
export function isEmeaLiabilitySlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

