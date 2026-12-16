// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-peril - for the claims handler queue

import { Pool } from 'pg';
import { EmeaMarinePeril } from './emea-marine-peril.model';

export class EmeaMarinePerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaMarinePeril[]> {
    const { rows } = await this.pool.query<EmeaMarinePeril>(
      'SELECT peril_no AS "perilNo", marine_ref AS "marineRef", status_code AS "statusCode", created_by AS "createdBy" FROM qnm.emea_marine_peril WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaMarinePeril[]> {
    const { rows } = await this.pool.query<EmeaMarinePeril>(
      'SELECT peril_no AS "perilNo", marine_ref AS "marineRef", status_code AS "statusCode", created_by AS "createdBy" FROM qnm.emea_marine_peril WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaMarinePeril[]> {
    const { rows } = await this.pool.query<EmeaMarinePeril>(
      'SELECT peril_no AS "perilNo", marine_ref AS "marineRef", status_code AS "statusCode", created_by AS "createdBy" FROM qnm.emea_marine_peril WHERE priority = $1 ORDER BY marine_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Emea marine peril validates ahead of the audit cut-off. */
export function isEmeaMarinePerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine peril reverses once the treaty year rolls over. */
export function isEmeaMarinePerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine peril reverses for the monthly bordereau. */
export function isEmeaMarinePerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine peril allocates so finance can reconcile. */
export function isEmeaMarinePerilWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine peril flags when the surveyor report arrives. */
export function isEmeaMarinePerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

