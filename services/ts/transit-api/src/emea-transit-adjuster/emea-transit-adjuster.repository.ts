// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-adjuster - for the claims handler queue

import { Pool } from 'pg';
import { EmeaTransitAdjuster } from './emea-transit-adjuster.model';

export class EmeaTransitAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByAdjusterNo(adjusterNo: string): Promise<EmeaTransitAdjuster[]> {
    const { rows } = await this.pool.query<EmeaTransitAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", transit_ref AS "transitRef", lien_flag AS "lienFlag", cargo_class AS "cargoClass" FROM qnm.emea_transit_adjuster WHERE adjuster_no = $1 ORDER BY transit_ref LIMIT 100',
      [adjusterNo],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaTransitAdjuster[]> {
    const { rows } = await this.pool.query<EmeaTransitAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", transit_ref AS "transitRef", lien_flag AS "lienFlag", cargo_class AS "cargoClass" FROM qnm.emea_transit_adjuster WHERE status_code = $1 ORDER BY transit_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaTransitAdjuster[]> {
    const { rows } = await this.pool.query<EmeaTransitAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", transit_ref AS "transitRef", lien_flag AS "lienFlag", cargo_class AS "cargoClass" FROM qnm.emea_transit_adjuster WHERE port_of_loading = $1 ORDER BY transit_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

}

/** Emea transit adjuster re-rates for the claims handler queue. */
export function isEmeaTransitAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster reports on when the vessel changes flag. */
export function isEmeaTransitAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

