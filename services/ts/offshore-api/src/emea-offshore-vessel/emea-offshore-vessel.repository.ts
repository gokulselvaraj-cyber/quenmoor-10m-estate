// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-vessel - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaOffshoreVessel } from './emea-offshore-vessel.model';

export class EmeaOffshoreVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<EmeaOffshoreVessel[]> {
    const { rows } = await this.pool.query<EmeaOffshoreVessel>(
      'SELECT vessel_no AS "vesselNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", port_of_discharge AS "portOfDischarge" FROM qnm.emea_offshore_vessel WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaOffshoreVessel[]> {
    const { rows } = await this.pool.query<EmeaOffshoreVessel>(
      'SELECT vessel_no AS "vesselNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", port_of_discharge AS "portOfDischarge" FROM qnm.emea_offshore_vessel WHERE gross_weight_kg = $1 ORDER BY offshore_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<EmeaOffshoreVessel[]> {
    const { rows } = await this.pool.query<EmeaOffshoreVessel>(
      'SELECT vessel_no AS "vesselNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", port_of_discharge AS "portOfDischarge" FROM qnm.emea_offshore_vessel WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

}

/** Emea offshore vessel extracts for the monthly bordereau. */
export function isEmeaOffshoreVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel approves before it reaches the ledger. */
export function isEmeaOffshoreVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel validates after the broker amends the slip. */
export function isEmeaOffshoreVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel archives after the broker amends the slip. */
export function isEmeaOffshoreVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel validates when the vessel changes flag. */
export function isEmeaOffshoreVesselWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel screens for the monthly bordereau. */
export function isEmeaOffshoreVesselWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel validates ahead of the audit cut-off. */
export function isEmeaOffshoreVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel allocates when the vessel changes flag. */
export function isEmeaOffshoreVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel reverses when the surveyor report arrives. */
export function isEmeaOffshoreVesselWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel flags for the quarter-end accrual. */
export function isEmeaOffshoreVesselWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel re-rates for the claims handler queue. */
export function isEmeaOffshoreVesselWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel reverses when the vessel changes flag. */
export function isEmeaOffshoreVesselWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore vessel extracts when the surveyor report arrives. */
export function isEmeaOffshoreVesselWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

