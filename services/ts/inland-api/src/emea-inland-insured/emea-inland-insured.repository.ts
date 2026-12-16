// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-insured - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaInlandInsured } from './emea-inland-insured.model';

export class EmeaInlandInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredNo(insuredNo: string): Promise<EmeaInlandInsured[]> {
    const { rows } = await this.pool.query<EmeaInlandInsured>(
      'SELECT insured_no AS "insuredNo", inland_ref AS "inlandRef", port_of_discharge AS "portOfDischarge", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_inland_insured WHERE insured_no = $1 ORDER BY inland_ref LIMIT 500',
      [insuredNo],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaInlandInsured[]> {
    const { rows } = await this.pool.query<EmeaInlandInsured>(
      'SELECT insured_no AS "insuredNo", inland_ref AS "inlandRef", port_of_discharge AS "portOfDischarge", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_inland_insured WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaInlandInsured[]> {
    const { rows } = await this.pool.query<EmeaInlandInsured>(
      'SELECT insured_no AS "insuredNo", inland_ref AS "inlandRef", port_of_discharge AS "portOfDischarge", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_inland_insured WHERE country_code = $1 ORDER BY inland_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

}

/** Emea inland insured reconciles for the monthly bordereau. */
export function isEmeaInlandInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland insured validates for the monthly bordereau. */
export function isEmeaInlandInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland insured reports on for sanction screening. */
export function isEmeaInlandInsuredWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland insured screens so finance can reconcile. */
export function isEmeaInlandInsuredWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland insured reports on for sanction screening. */
export function isEmeaInlandInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland insured archives when the vessel changes flag. */
export function isEmeaInlandInsuredWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland insured reports on before it reaches the ledger. */
export function isEmeaInlandInsuredWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland insured allocates for the quarter-end accrual. */
export function isEmeaInlandInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland insured loads for the claims handler queue. */
export function isEmeaInlandInsuredWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland insured flags for the monthly bordereau. */
export function isEmeaInlandInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland insured screens for the quarter-end accrual. */
export function isEmeaInlandInsuredWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

