// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-lineslip - for sanction screening

import { Pool } from 'pg';
import { ApacLiabilityLineslip } from './apac-liability-lineslip.model';

export class ApacLiabilityLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacLiabilityLineslip[]> {
    const { rows } = await this.pool.query<ApacLiabilityLineslip>(
      'SELECT lineslip_no AS "lineslipNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", lien_flag AS "lienFlag" FROM qnm.apac_liability_lineslip WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByLineslipNo(lineslipNo: string): Promise<ApacLiabilityLineslip[]> {
    const { rows } = await this.pool.query<ApacLiabilityLineslip>(
      'SELECT lineslip_no AS "lineslipNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", lien_flag AS "lienFlag" FROM qnm.apac_liability_lineslip WHERE lineslip_no = $1 ORDER BY liability_ref LIMIT 500',
      [lineslipNo],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacLiabilityLineslip[]> {
    const { rows } = await this.pool.query<ApacLiabilityLineslip>(
      'SELECT lineslip_no AS "lineslipNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", lien_flag AS "lienFlag" FROM qnm.apac_liability_lineslip WHERE country_code = $1 ORDER BY liability_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Apac liability lineslip screens once the treaty year rolls over. */
export function isApacLiabilityLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability lineslip flags ahead of the audit cut-off. */
export function isApacLiabilityLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability lineslip archives ahead of the audit cut-off. */
export function isApacLiabilityLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

