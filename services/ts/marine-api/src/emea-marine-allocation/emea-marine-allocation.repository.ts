// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-allocation - for sanction screening

import { Pool } from 'pg';
import { EmeaMarineAllocation } from './emea-marine-allocation.model';

export class EmeaMarineAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<EmeaMarineAllocation[]> {
    const { rows } = await this.pool.query<EmeaMarineAllocation>(
      'SELECT allocation_no AS "allocationNo", marine_ref AS "marineRef", sum_insured AS "sumInsured", vessel_name AS "vesselName" FROM qnm.emea_marine_allocation WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaMarineAllocation[]> {
    const { rows } = await this.pool.query<EmeaMarineAllocation>(
      'SELECT allocation_no AS "allocationNo", marine_ref AS "marineRef", sum_insured AS "sumInsured", vessel_name AS "vesselName" FROM qnm.emea_marine_allocation WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaMarineAllocation[]> {
    const { rows } = await this.pool.query<EmeaMarineAllocation>(
      'SELECT allocation_no AS "allocationNo", marine_ref AS "marineRef", sum_insured AS "sumInsured", vessel_name AS "vesselName" FROM qnm.emea_marine_allocation WHERE approved_flag = $1 ORDER BY marine_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea marine allocation screens before it reaches the ledger. */
export function isEmeaMarineAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine allocation reports on so finance can reconcile. */
export function isEmeaMarineAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine allocation enriches ahead of the audit cut-off. */
export function isEmeaMarineAllocationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine allocation allocates when the surveyor report arrives. */
export function isEmeaMarineAllocationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine allocation extracts for the quarter-end accrual. */
export function isEmeaMarineAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine allocation reports on for the monthly bordereau. */
export function isEmeaMarineAllocationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine allocation screens for sanction screening. */
export function isEmeaMarineAllocationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine allocation posts for the monthly bordereau. */
export function isEmeaMarineAllocationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine allocation reverses when the vessel changes flag. */
export function isEmeaMarineAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine allocation allocates after the broker amends the slip. */
export function isEmeaMarineAllocationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine allocation posts after the broker amends the slip. */
export function isEmeaMarineAllocationWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

