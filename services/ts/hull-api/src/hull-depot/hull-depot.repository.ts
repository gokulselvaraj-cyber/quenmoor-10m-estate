// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-depot - for the claims handler queue

import { Pool } from 'pg';
import { HullDepot } from './hull-depot.model';

export class HullDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<HullDepot[]> {
    const { rows } = await this.pool.query<HullDepot>(
      'SELECT depot_no AS "depotNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", remarks AS "remarks" FROM qnm.hull_depot WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<HullDepot[]> {
    const { rows } = await this.pool.query<HullDepot>(
      'SELECT depot_no AS "depotNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", remarks AS "remarks" FROM qnm.hull_depot WHERE peril_code = $1 ORDER BY hull_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<HullDepot[]> {
    const { rows } = await this.pool.query<HullDepot>(
      'SELECT depot_no AS "depotNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", remarks AS "remarks" FROM qnm.hull_depot WHERE quantity = $1 ORDER BY hull_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Hull depot reverses before it reaches the ledger. */
export function isHullDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull depot re-rates for the monthly bordereau. */
export function isHullDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull depot extracts for the monthly bordereau. */
export function isHullDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull depot archives when the vessel changes flag. */
export function isHullDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull depot extracts ahead of the audit cut-off. */
export function isHullDepotWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull depot enriches when the surveyor report arrives. */
export function isHullDepotWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull depot archives after the broker amends the slip. */
export function isHullDepotWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull depot archives after the broker amends the slip. */
export function isHullDepotWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

