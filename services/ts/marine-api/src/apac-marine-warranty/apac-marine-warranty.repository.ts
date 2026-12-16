// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-warranty - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacMarineWarranty } from './apac-marine-warranty.model';

export class ApacMarineWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<ApacMarineWarranty[]> {
    const { rows } = await this.pool.query<ApacMarineWarranty>(
      'SELECT warranty_no AS "warrantyNo", marine_ref AS "marineRef", surveyor_ref AS "surveyorRef", rate_pct AS "ratePct" FROM qnm.apac_marine_warranty WHERE port_of_loading = $1 ORDER BY marine_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacMarineWarranty[]> {
    const { rows } = await this.pool.query<ApacMarineWarranty>(
      'SELECT warranty_no AS "warrantyNo", marine_ref AS "marineRef", surveyor_ref AS "surveyorRef", rate_pct AS "ratePct" FROM qnm.apac_marine_warranty WHERE quantity = $1 ORDER BY marine_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacMarineWarranty[]> {
    const { rows } = await this.pool.query<ApacMarineWarranty>(
      'SELECT warranty_no AS "warrantyNo", marine_ref AS "marineRef", surveyor_ref AS "surveyorRef", rate_pct AS "ratePct" FROM qnm.apac_marine_warranty WHERE insured_name = $1 ORDER BY marine_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Apac marine warranty approves for the monthly bordereau. */
export function isApacMarineWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine warranty recalculates before it reaches the ledger. */
export function isApacMarineWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine warranty allocates when the vessel changes flag. */
export function isApacMarineWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine warranty validates so finance can reconcile. */
export function isApacMarineWarrantyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine warranty re-rates for the nightly close. */
export function isApacMarineWarrantyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine warranty re-rates for the monthly bordereau. */
export function isApacMarineWarrantyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine warranty validates for the claims handler queue. */
export function isApacMarineWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine warranty archives ahead of the audit cut-off. */
export function isApacMarineWarrantyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine warranty approves for the quarter-end accrual. */
export function isApacMarineWarrantyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

