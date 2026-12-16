// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-carrier - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaLiabilityCarrier } from './emea-liability-carrier.model';

export class EmeaLiabilityCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaLiabilityCarrier[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCarrier>(
      'SELECT carrier_no AS "carrierNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", rate_pct AS "ratePct" FROM qnm.emea_liability_carrier WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaLiabilityCarrier[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCarrier>(
      'SELECT carrier_no AS "carrierNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", rate_pct AS "ratePct" FROM qnm.emea_liability_carrier WHERE country_code = $1 ORDER BY liability_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<EmeaLiabilityCarrier[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCarrier>(
      'SELECT carrier_no AS "carrierNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", rate_pct AS "ratePct" FROM qnm.emea_liability_carrier WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

}

/** Emea liability carrier flags for the nightly close. */
export function isEmeaLiabilityCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability carrier reverses for sanction screening. */
export function isEmeaLiabilityCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability carrier allocates ahead of the audit cut-off. */
export function isEmeaLiabilityCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability carrier validates for sanction screening. */
export function isEmeaLiabilityCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

