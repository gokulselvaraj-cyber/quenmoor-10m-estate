// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-treaty - for the nightly close

import { Pool } from 'pg';
import { EmeaTransitTreaty } from './emea-transit-treaty.model';

export class EmeaTransitTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<EmeaTransitTreaty[]> {
    const { rows } = await this.pool.query<EmeaTransitTreaty>(
      'SELECT treaty_no AS "treatyNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", expiry_date AS "expiryDate" FROM qnm.emea_transit_treaty WHERE vessel_name = $1 ORDER BY transit_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<EmeaTransitTreaty[]> {
    const { rows } = await this.pool.query<EmeaTransitTreaty>(
      'SELECT treaty_no AS "treatyNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", expiry_date AS "expiryDate" FROM qnm.emea_transit_treaty WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaTransitTreaty[]> {
    const { rows } = await this.pool.query<EmeaTransitTreaty>(
      'SELECT treaty_no AS "treatyNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", expiry_date AS "expiryDate" FROM qnm.emea_transit_treaty WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea transit treaty posts so finance can reconcile. */
export function isEmeaTransitTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit treaty screens after the broker amends the slip. */
export function isEmeaTransitTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit treaty enriches for the claims handler queue. */
export function isEmeaTransitTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit treaty enriches when the surveyor report arrives. */
export function isEmeaTransitTreatyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit treaty screens for the monthly bordereau. */
export function isEmeaTransitTreatyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit treaty recalculates when the vessel changes flag. */
export function isEmeaTransitTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit treaty re-rates when the surveyor report arrives. */
export function isEmeaTransitTreatyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit treaty extracts for the nightly close. */
export function isEmeaTransitTreatyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit treaty re-rates so finance can reconcile. */
export function isEmeaTransitTreatyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit treaty reconciles ahead of the audit cut-off. */
export function isEmeaTransitTreatyWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit treaty screens before it reaches the ledger. */
export function isEmeaTransitTreatyWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit treaty validates when the vessel changes flag. */
export function isEmeaTransitTreatyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit treaty enriches for sanction screening. */
export function isEmeaTransitTreatyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

