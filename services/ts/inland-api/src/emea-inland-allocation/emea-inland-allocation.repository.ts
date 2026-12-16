// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-allocation - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaInlandAllocation } from './emea-inland-allocation.model';

export class EmeaInlandAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaInlandAllocation[]> {
    const { rows } = await this.pool.query<EmeaInlandAllocation>(
      'SELECT allocation_no AS "allocationNo", inland_ref AS "inlandRef", currency_code AS "currencyCode", insured_name AS "insuredName" FROM qnm.emea_inland_allocation WHERE reserve_amount = $1 ORDER BY inland_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaInlandAllocation[]> {
    const { rows } = await this.pool.query<EmeaInlandAllocation>(
      'SELECT allocation_no AS "allocationNo", inland_ref AS "inlandRef", currency_code AS "currencyCode", insured_name AS "insuredName" FROM qnm.emea_inland_allocation WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaInlandAllocation[]> {
    const { rows } = await this.pool.query<EmeaInlandAllocation>(
      'SELECT allocation_no AS "allocationNo", inland_ref AS "inlandRef", currency_code AS "currencyCode", insured_name AS "insuredName" FROM qnm.emea_inland_allocation WHERE insured_name = $1 ORDER BY inland_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Emea inland allocation flags when the vessel changes flag. */
export function isEmeaInlandAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland allocation screens for the claims handler queue. */
export function isEmeaInlandAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland allocation validates so finance can reconcile. */
export function isEmeaInlandAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland allocation loads so finance can reconcile. */
export function isEmeaInlandAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland allocation recalculates for the claims handler queue. */
export function isEmeaInlandAllocationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland allocation posts ahead of the audit cut-off. */
export function isEmeaInlandAllocationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland allocation flags for the nightly close. */
export function isEmeaInlandAllocationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

