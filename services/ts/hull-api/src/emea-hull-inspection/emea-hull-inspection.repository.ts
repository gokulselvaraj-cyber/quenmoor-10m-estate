// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-inspection - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaHullInspection } from './emea-hull-inspection.model';

export class EmeaHullInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaHullInspection[]> {
    const { rows } = await this.pool.query<EmeaHullInspection>(
      'SELECT inspection_no AS "inspectionNo", hull_ref AS "hullRef", cargo_class AS "cargoClass", created_ts AS "createdTs" FROM qnm.emea_hull_inspection WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaHullInspection[]> {
    const { rows } = await this.pool.query<EmeaHullInspection>(
      'SELECT inspection_no AS "inspectionNo", hull_ref AS "hullRef", cargo_class AS "cargoClass", created_ts AS "createdTs" FROM qnm.emea_hull_inspection WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaHullInspection[]> {
    const { rows } = await this.pool.query<EmeaHullInspection>(
      'SELECT inspection_no AS "inspectionNo", hull_ref AS "hullRef", cargo_class AS "cargoClass", created_ts AS "createdTs" FROM qnm.emea_hull_inspection WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea hull inspection archives before it reaches the ledger. */
export function isEmeaHullInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull inspection re-rates for the nightly close. */
export function isEmeaHullInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull inspection approves for the claims handler queue. */
export function isEmeaHullInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull inspection archives so finance can reconcile. */
export function isEmeaHullInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

