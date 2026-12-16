// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-bordereau - for sanction screening

import { Pool } from 'pg';
import { MarineBordereau } from './marine-bordereau.model';

export class MarineBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<MarineBordereau[]> {
    const { rows } = await this.pool.query<MarineBordereau>(
      'SELECT bordereau_no AS "bordereauNo", marine_ref AS "marineRef", priority AS "priority", port_of_discharge AS "portOfDischarge" FROM qnm.marine_bordereau WHERE status_code = $1 ORDER BY marine_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<MarineBordereau[]> {
    const { rows } = await this.pool.query<MarineBordereau>(
      'SELECT bordereau_no AS "bordereauNo", marine_ref AS "marineRef", priority AS "priority", port_of_discharge AS "portOfDischarge" FROM qnm.marine_bordereau WHERE priority = $1 ORDER BY marine_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<MarineBordereau[]> {
    const { rows } = await this.pool.query<MarineBordereau>(
      'SELECT bordereau_no AS "bordereauNo", marine_ref AS "marineRef", priority AS "priority", port_of_discharge AS "portOfDischarge" FROM qnm.marine_bordereau WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Marine bordereau loads after the broker amends the slip. */
export function isMarineBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine bordereau re-rates ahead of the audit cut-off. */
export function isMarineBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine bordereau enriches when the vessel changes flag. */
export function isMarineBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

