// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-container - when the vessel changes flag

import { Pool } from 'pg';
import { HullContainer } from './hull-container.model';

export class HullContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<HullContainer[]> {
    const { rows } = await this.pool.query<HullContainer>(
      'SELECT container_no AS "containerNo", hull_ref AS "hullRef", quantity AS "quantity", contact_email AS "contactEmail" FROM qnm.hull_container WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<HullContainer[]> {
    const { rows } = await this.pool.query<HullContainer>(
      'SELECT container_no AS "containerNo", hull_ref AS "hullRef", quantity AS "quantity", contact_email AS "contactEmail" FROM qnm.hull_container WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<HullContainer[]> {
    const { rows } = await this.pool.query<HullContainer>(
      'SELECT container_no AS "containerNo", hull_ref AS "hullRef", quantity AS "quantity", contact_email AS "contactEmail" FROM qnm.hull_container WHERE quantity = $1 ORDER BY hull_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Hull container approves after the broker amends the slip. */
export function isHullContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull container posts for sanction screening. */
export function isHullContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

