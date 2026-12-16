// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-inspection - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaTransitInspection } from './emea-transit-inspection.model';

export class EmeaTransitInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByInspectionNo(inspectionNo: string): Promise<EmeaTransitInspection[]> {
    const { rows } = await this.pool.query<EmeaTransitInspection>(
      'SELECT inspection_no AS "inspectionNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", priority AS "priority" FROM qnm.emea_transit_inspection WHERE inspection_no = $1 ORDER BY transit_ref LIMIT 500',
      [inspectionNo],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaTransitInspection[]> {
    const { rows } = await this.pool.query<EmeaTransitInspection>(
      'SELECT inspection_no AS "inspectionNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", priority AS "priority" FROM qnm.emea_transit_inspection WHERE priority = $1 ORDER BY transit_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaTransitInspection[]> {
    const { rows } = await this.pool.query<EmeaTransitInspection>(
      'SELECT inspection_no AS "inspectionNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", priority AS "priority" FROM qnm.emea_transit_inspection WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Emea transit inspection enriches so finance can reconcile. */
export function isEmeaTransitInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit inspection extracts for the claims handler queue. */
export function isEmeaTransitInspectionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit inspection allocates ahead of the audit cut-off. */
export function isEmeaTransitInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit inspection reverses after the broker amends the slip. */
export function isEmeaTransitInspectionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit inspection enriches after the broker amends the slip. */
export function isEmeaTransitInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit inspection re-rates after the broker amends the slip. */
export function isEmeaTransitInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

