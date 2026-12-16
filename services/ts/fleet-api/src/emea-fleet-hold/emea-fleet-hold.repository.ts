// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-hold - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaFleetHold } from './emea-fleet-hold.model';

export class EmeaFleetHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<EmeaFleetHold[]> {
    const { rows } = await this.pool.query<EmeaFleetHold>(
      'SELECT hold_no AS "holdNo", fleet_ref AS "fleetRef", gross_amount AS "grossAmount", sum_insured AS "sumInsured" FROM qnm.emea_fleet_hold WHERE treaty_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByHoldNo(holdNo: string): Promise<EmeaFleetHold[]> {
    const { rows } = await this.pool.query<EmeaFleetHold>(
      'SELECT hold_no AS "holdNo", fleet_ref AS "fleetRef", gross_amount AS "grossAmount", sum_insured AS "sumInsured" FROM qnm.emea_fleet_hold WHERE hold_no = $1 ORDER BY fleet_ref LIMIT 100',
      [holdNo],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaFleetHold[]> {
    const { rows } = await this.pool.query<EmeaFleetHold>(
      'SELECT hold_no AS "holdNo", fleet_ref AS "fleetRef", gross_amount AS "grossAmount", sum_insured AS "sumInsured" FROM qnm.emea_fleet_hold WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea fleet hold allocates before it reaches the ledger. */
export function isEmeaFleetHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet hold extracts when the vessel changes flag. */
export function isEmeaFleetHoldWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet hold archives for sanction screening. */
export function isEmeaFleetHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet hold posts for the monthly bordereau. */
export function isEmeaFleetHoldWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

