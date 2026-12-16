// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-deductible - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaReinsuranceDeductible } from './emea-reinsurance-deductible.model';

export class EmeaReinsuranceDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<EmeaReinsuranceDeductible[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceDeductible>(
      'SELECT deductible_no AS "deductibleNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", vessel_name AS "vesselName" FROM qnm.emea_reinsurance_deductible WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByReinsuranceRef(reinsuranceRef: string): Promise<EmeaReinsuranceDeductible[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceDeductible>(
      'SELECT deductible_no AS "deductibleNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", vessel_name AS "vesselName" FROM qnm.emea_reinsurance_deductible WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaReinsuranceDeductible[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceDeductible>(
      'SELECT deductible_no AS "deductibleNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", vessel_name AS "vesselName" FROM qnm.emea_reinsurance_deductible WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Emea reinsurance deductible extracts when the vessel changes flag. */
export function isEmeaReinsuranceDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible re-rates ahead of the audit cut-off. */
export function isEmeaReinsuranceDeductibleWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible allocates after the broker amends the slip. */
export function isEmeaReinsuranceDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible re-rates when the vessel changes flag. */
export function isEmeaReinsuranceDeductibleWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible extracts once the treaty year rolls over. */
export function isEmeaReinsuranceDeductibleWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible reverses before it reaches the ledger. */
export function isEmeaReinsuranceDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible reports on when the surveyor report arrives. */
export function isEmeaReinsuranceDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible reports on for the quarter-end accrual. */
export function isEmeaReinsuranceDeductibleWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

