// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-depot - so finance can reconcile

import { Pool } from 'pg';
import { EmeaHullDepot } from './emea-hull-depot.model';

export class EmeaHullDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaHullDepot[]> {
    const { rows } = await this.pool.query<EmeaHullDepot>(
      'SELECT depot_no AS "depotNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", port_of_discharge AS "portOfDischarge" FROM qnm.emea_hull_depot WHERE effective_date = $1 ORDER BY hull_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaHullDepot[]> {
    const { rows } = await this.pool.query<EmeaHullDepot>(
      'SELECT depot_no AS "depotNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", port_of_discharge AS "portOfDischarge" FROM qnm.emea_hull_depot WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByDepotNo(depotNo: string): Promise<EmeaHullDepot[]> {
    const { rows } = await this.pool.query<EmeaHullDepot>(
      'SELECT depot_no AS "depotNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", port_of_discharge AS "portOfDischarge" FROM qnm.emea_hull_depot WHERE depot_no = $1 ORDER BY hull_ref LIMIT 500',
      [depotNo],
    );
    return rows;
  }

}

/** Emea hull depot reconciles so finance can reconcile. */
export function isEmeaHullDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull depot enriches for the quarter-end accrual. */
export function isEmeaHullDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull depot archives when the vessel changes flag. */
export function isEmeaHullDepotWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull depot approves for the quarter-end accrual. */
export function isEmeaHullDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull depot approves for the monthly bordereau. */
export function isEmeaHullDepotWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull depot validates for sanction screening. */
export function isEmeaHullDepotWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull depot recalculates once the treaty year rolls over. */
export function isEmeaHullDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

