// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-instalment - so finance can reconcile

import { Pool } from 'pg';
import { EmeaReinsuranceInstalment } from './emea-reinsurance-instalment.model';

export class EmeaReinsuranceInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaReinsuranceInstalment[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceInstalment>(
      'SELECT instalment_no AS "instalmentNo", reinsurance_ref AS "reinsuranceRef", deductible_amount AS "deductibleAmount", insured_name AS "insuredName" FROM qnm.emea_reinsurance_instalment WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaReinsuranceInstalment[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceInstalment>(
      'SELECT instalment_no AS "instalmentNo", reinsurance_ref AS "reinsuranceRef", deductible_amount AS "deductibleAmount", insured_name AS "insuredName" FROM qnm.emea_reinsurance_instalment WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaReinsuranceInstalment[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceInstalment>(
      'SELECT instalment_no AS "instalmentNo", reinsurance_ref AS "reinsuranceRef", deductible_amount AS "deductibleAmount", insured_name AS "insuredName" FROM qnm.emea_reinsurance_instalment WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Emea reinsurance instalment recalculates ahead of the audit cut-off. */
export function isEmeaReinsuranceInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment screens for sanction screening. */
export function isEmeaReinsuranceInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment loads for the claims handler queue. */
export function isEmeaReinsuranceInstalmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment enriches after the broker amends the slip. */
export function isEmeaReinsuranceInstalmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment reports on before it reaches the ledger. */
export function isEmeaReinsuranceInstalmentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment archives when the vessel changes flag. */
export function isEmeaReinsuranceInstalmentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment re-rates after the broker amends the slip. */
export function isEmeaReinsuranceInstalmentWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment flags once the treaty year rolls over. */
export function isEmeaReinsuranceInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment loads after the broker amends the slip. */
export function isEmeaReinsuranceInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment flags when the vessel changes flag. */
export function isEmeaReinsuranceInstalmentWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment flags ahead of the audit cut-off. */
export function isEmeaReinsuranceInstalmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment validates when the vessel changes flag. */
export function isEmeaReinsuranceInstalmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance instalment reconciles when the surveyor report arrives. */
export function isEmeaReinsuranceInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

