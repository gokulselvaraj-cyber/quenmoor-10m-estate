// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-accumulation - for sanction screening

import { Pool } from 'pg';
import { HullAccumulation } from './hull-accumulation.model';

export class HullAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<HullAccumulation[]> {
    const { rows } = await this.pool.query<HullAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", hull_ref AS "hullRef", insured_name AS "insuredName", vessel_name AS "vesselName" FROM qnm.hull_accumulation WHERE port_of_discharge = $1 ORDER BY hull_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<HullAccumulation[]> {
    const { rows } = await this.pool.query<HullAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", hull_ref AS "hullRef", insured_name AS "insuredName", vessel_name AS "vesselName" FROM qnm.hull_accumulation WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByVesselName2(vesselName: string): Promise<HullAccumulation[]> {
    const { rows } = await this.pool.query<HullAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", hull_ref AS "hullRef", insured_name AS "insuredName", vessel_name AS "vesselName" FROM qnm.hull_accumulation WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Hull accumulation flags for the claims handler queue. */
export function isHullAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull accumulation enriches so finance can reconcile. */
export function isHullAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull accumulation validates ahead of the audit cut-off. */
export function isHullAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull accumulation reconciles ahead of the audit cut-off. */
export function isHullAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

