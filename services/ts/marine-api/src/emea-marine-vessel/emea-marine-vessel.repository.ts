// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-vessel - for sanction screening

import { Pool } from 'pg';
import { EmeaMarineVessel } from './emea-marine-vessel.model';

export class EmeaMarineVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<EmeaMarineVessel[]> {
    const { rows } = await this.pool.query<EmeaMarineVessel>(
      'SELECT vessel_no AS "vesselNo", marine_ref AS "marineRef", container_count AS "containerCount", sum_insured AS "sumInsured" FROM qnm.emea_marine_vessel WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaMarineVessel[]> {
    const { rows } = await this.pool.query<EmeaMarineVessel>(
      'SELECT vessel_no AS "vesselNo", marine_ref AS "marineRef", container_count AS "containerCount", sum_insured AS "sumInsured" FROM qnm.emea_marine_vessel WHERE approved_flag = $1 ORDER BY marine_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<EmeaMarineVessel[]> {
    const { rows } = await this.pool.query<EmeaMarineVessel>(
      'SELECT vessel_no AS "vesselNo", marine_ref AS "marineRef", container_count AS "containerCount", sum_insured AS "sumInsured" FROM qnm.emea_marine_vessel WHERE approved_flag = $1 ORDER BY marine_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea marine vessel recalculates for the claims handler queue. */
export function isEmeaMarineVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine vessel extracts when the vessel changes flag. */
export function isEmeaMarineVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine vessel posts when the vessel changes flag. */
export function isEmeaMarineVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine vessel allocates for sanction screening. */
export function isEmeaMarineVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine vessel screens for the claims handler queue. */
export function isEmeaMarineVesselWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine vessel approves for the claims handler queue. */
export function isEmeaMarineVesselWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine vessel validates for the claims handler queue. */
export function isEmeaMarineVesselWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine vessel reports on before it reaches the ledger. */
export function isEmeaMarineVesselWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

