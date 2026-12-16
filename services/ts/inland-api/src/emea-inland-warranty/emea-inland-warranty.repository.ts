// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-warranty - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaInlandWarranty } from './emea-inland-warranty.model';

export class EmeaInlandWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandWarranty[]> {
    const { rows } = await this.pool.query<EmeaInlandWarranty>(
      'SELECT warranty_no AS "warrantyNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", sum_insured AS "sumInsured" FROM qnm.emea_inland_warranty WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaInlandWarranty[]> {
    const { rows } = await this.pool.query<EmeaInlandWarranty>(
      'SELECT warranty_no AS "warrantyNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", sum_insured AS "sumInsured" FROM qnm.emea_inland_warranty WHERE vessel_name = $1 ORDER BY inland_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaInlandWarranty[]> {
    const { rows } = await this.pool.query<EmeaInlandWarranty>(
      'SELECT warranty_no AS "warrantyNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", sum_insured AS "sumInsured" FROM qnm.emea_inland_warranty WHERE net_amount = $1 ORDER BY inland_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Emea inland warranty approves for sanction screening. */
export function isEmeaInlandWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland warranty reconciles for the nightly close. */
export function isEmeaInlandWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty flags when the vessel changes flag. */
export function isEmeaInlandWarrantyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty allocates for the monthly bordereau. */
export function isEmeaInlandWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty posts for the monthly bordereau. */
export function isEmeaInlandWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland warranty flags for the nightly close. */
export function isEmeaInlandWarrantyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty extracts for the claims handler queue. */
export function isEmeaInlandWarrantyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland warranty approves for the nightly close. */
export function isEmeaInlandWarrantyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland warranty enriches for the monthly bordereau. */
export function isEmeaInlandWarrantyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland warranty enriches when the vessel changes flag. */
export function isEmeaInlandWarrantyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland warranty reconciles for the claims handler queue. */
export function isEmeaInlandWarrantyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty loads for the claims handler queue. */
export function isEmeaInlandWarrantyWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty reconciles when the surveyor report arrives. */
export function isEmeaInlandWarrantyWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

