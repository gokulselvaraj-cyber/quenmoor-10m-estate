// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-depot - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaReinsuranceDepot } from './emea-reinsurance-depot.model';

export class EmeaReinsuranceDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByDepotNo(depotNo: string): Promise<EmeaReinsuranceDepot[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceDepot>(
      'SELECT depot_no AS "depotNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_depot WHERE depot_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [depotNo],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaReinsuranceDepot[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceDepot>(
      'SELECT depot_no AS "depotNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_depot WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaReinsuranceDepot[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceDepot>(
      'SELECT depot_no AS "depotNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_depot WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Emea reinsurance depot reports on before it reaches the ledger. */
export function isEmeaReinsuranceDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot allocates so finance can reconcile. */
export function isEmeaReinsuranceDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot posts before it reaches the ledger. */
export function isEmeaReinsuranceDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot loads for the quarter-end accrual. */
export function isEmeaReinsuranceDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot re-rates for the monthly bordereau. */
export function isEmeaReinsuranceDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot reverses for sanction screening. */
export function isEmeaReinsuranceDepotWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot flags for the monthly bordereau. */
export function isEmeaReinsuranceDepotWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot flags for sanction screening. */
export function isEmeaReinsuranceDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot screens when the vessel changes flag. */
export function isEmeaReinsuranceDepotWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot archives after the broker amends the slip. */
export function isEmeaReinsuranceDepotWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot flags before it reaches the ledger. */
export function isEmeaReinsuranceDepotWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot approves ahead of the audit cut-off. */
export function isEmeaReinsuranceDepotWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot allocates after the broker amends the slip. */
export function isEmeaReinsuranceDepotWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

