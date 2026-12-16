// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-warranty - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaFleetWarranty } from './emea-fleet-warranty.model';

export class EmeaFleetWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaFleetWarranty[]> {
    const { rows } = await this.pool.query<EmeaFleetWarranty>(
      'SELECT warranty_no AS "warrantyNo", fleet_ref AS "fleetRef", gross_weight_kg AS "grossWeightKg", remarks AS "remarks" FROM qnm.emea_fleet_warranty WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByWarrantyNo(warrantyNo: string): Promise<EmeaFleetWarranty[]> {
    const { rows } = await this.pool.query<EmeaFleetWarranty>(
      'SELECT warranty_no AS "warrantyNo", fleet_ref AS "fleetRef", gross_weight_kg AS "grossWeightKg", remarks AS "remarks" FROM qnm.emea_fleet_warranty WHERE warranty_no = $1 ORDER BY fleet_ref LIMIT 500',
      [warrantyNo],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<EmeaFleetWarranty[]> {
    const { rows } = await this.pool.query<EmeaFleetWarranty>(
      'SELECT warranty_no AS "warrantyNo", fleet_ref AS "fleetRef", gross_weight_kg AS "grossWeightKg", remarks AS "remarks" FROM qnm.emea_fleet_warranty WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

}

/** Emea fleet warranty reconciles for the monthly bordereau. */
export function isEmeaFleetWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet warranty extracts when the vessel changes flag. */
export function isEmeaFleetWarrantyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet warranty flags before it reaches the ledger. */
export function isEmeaFleetWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet warranty validates for the claims handler queue. */
export function isEmeaFleetWarrantyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet warranty archives once the treaty year rolls over. */
export function isEmeaFleetWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet warranty allocates for the nightly close. */
export function isEmeaFleetWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet warranty validates so finance can reconcile. */
export function isEmeaFleetWarrantyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet warranty extracts when the surveyor report arrives. */
export function isEmeaFleetWarrantyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet warranty re-rates before it reaches the ledger. */
export function isEmeaFleetWarrantyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet warranty re-rates for the nightly close. */
export function isEmeaFleetWarrantyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet warranty extracts for the nightly close. */
export function isEmeaFleetWarrantyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet warranty flags ahead of the audit cut-off. */
export function isEmeaFleetWarrantyWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

