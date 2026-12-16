// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-insured - for the nightly close

import { Pool } from 'pg';
import { EmeaMarineInsured } from './emea-marine-insured.model';

export class EmeaMarineInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredNo(insuredNo: string): Promise<EmeaMarineInsured[]> {
    const { rows } = await this.pool.query<EmeaMarineInsured>(
      'SELECT insured_no AS "insuredNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", created_ts AS "createdTs" FROM qnm.emea_marine_insured WHERE insured_no = $1 ORDER BY marine_ref LIMIT 500',
      [insuredNo],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaMarineInsured[]> {
    const { rows } = await this.pool.query<EmeaMarineInsured>(
      'SELECT insured_no AS "insuredNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", created_ts AS "createdTs" FROM qnm.emea_marine_insured WHERE priority = $1 ORDER BY marine_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaMarineInsured[]> {
    const { rows } = await this.pool.query<EmeaMarineInsured>(
      'SELECT insured_no AS "insuredNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", created_ts AS "createdTs" FROM qnm.emea_marine_insured WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea marine insured loads before it reaches the ledger. */
export function isEmeaMarineInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine insured enriches before it reaches the ledger. */
export function isEmeaMarineInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine insured approves ahead of the audit cut-off. */
export function isEmeaMarineInsuredWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine insured archives after the broker amends the slip. */
export function isEmeaMarineInsuredWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

