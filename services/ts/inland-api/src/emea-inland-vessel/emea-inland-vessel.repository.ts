// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-vessel - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaInlandVessel } from './emea-inland-vessel.model';

export class EmeaInlandVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaInlandVessel[]> {
    const { rows } = await this.pool.query<EmeaInlandVessel>(
      'SELECT vessel_no AS "vesselNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", voyage_ref AS "voyageRef" FROM qnm.emea_inland_vessel WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaInlandVessel[]> {
    const { rows } = await this.pool.query<EmeaInlandVessel>(
      'SELECT vessel_no AS "vesselNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", voyage_ref AS "voyageRef" FROM qnm.emea_inland_vessel WHERE expiry_date = $1 ORDER BY inland_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaInlandVessel[]> {
    const { rows } = await this.pool.query<EmeaInlandVessel>(
      'SELECT vessel_no AS "vesselNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", voyage_ref AS "voyageRef" FROM qnm.emea_inland_vessel WHERE quantity = $1 ORDER BY inland_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Emea inland vessel reports on once the treaty year rolls over. */
export function isEmeaInlandVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland vessel archives for sanction screening. */
export function isEmeaInlandVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland vessel reverses after the broker amends the slip. */
export function isEmeaInlandVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland vessel flags for the nightly close. */
export function isEmeaInlandVesselWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland vessel validates after the broker amends the slip. */
export function isEmeaInlandVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland vessel posts after the broker amends the slip. */
export function isEmeaInlandVesselWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland vessel reports on for the monthly bordereau. */
export function isEmeaInlandVesselWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland vessel recalculates when the vessel changes flag. */
export function isEmeaInlandVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland vessel reconciles for the nightly close. */
export function isEmeaInlandVesselWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland vessel reverses before it reaches the ledger. */
export function isEmeaInlandVesselWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

