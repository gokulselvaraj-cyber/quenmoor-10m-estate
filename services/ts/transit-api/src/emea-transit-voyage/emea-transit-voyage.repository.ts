// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-voyage - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaTransitVoyage } from './emea-transit-voyage.model';

export class EmeaTransitVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<EmeaTransitVoyage[]> {
    const { rows } = await this.pool.query<EmeaTransitVoyage>(
      'SELECT voyage_no AS "voyageNo", transit_ref AS "transitRef", insured_name AS "insuredName", rate_pct AS "ratePct" FROM qnm.emea_transit_voyage WHERE insured_name = $1 ORDER BY transit_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByInsuredName2(insuredName: string): Promise<EmeaTransitVoyage[]> {
    const { rows } = await this.pool.query<EmeaTransitVoyage>(
      'SELECT voyage_no AS "voyageNo", transit_ref AS "transitRef", insured_name AS "insuredName", rate_pct AS "ratePct" FROM qnm.emea_transit_voyage WHERE insured_name = $1 ORDER BY transit_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaTransitVoyage[]> {
    const { rows } = await this.pool.query<EmeaTransitVoyage>(
      'SELECT voyage_no AS "voyageNo", transit_ref AS "transitRef", insured_name AS "insuredName", rate_pct AS "ratePct" FROM qnm.emea_transit_voyage WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea transit voyage enriches when the surveyor report arrives. */
export function isEmeaTransitVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit voyage reports on for the claims handler queue. */
export function isEmeaTransitVoyageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit voyage loads for the monthly bordereau. */
export function isEmeaTransitVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

