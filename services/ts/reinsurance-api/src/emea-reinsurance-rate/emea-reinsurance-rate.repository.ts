// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-rate - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaReinsuranceRate } from './emea-reinsurance-rate.model';

export class EmeaReinsuranceRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByReinsuranceRef(reinsuranceRef: string): Promise<EmeaReinsuranceRate[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceRate>(
      'SELECT rate_no AS "rateNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_rate WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaReinsuranceRate[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceRate>(
      'SELECT rate_no AS "rateNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_rate WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaReinsuranceRate[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceRate>(
      'SELECT rate_no AS "rateNo", reinsurance_ref AS "reinsuranceRef", country_code AS "countryCode", tax_amount AS "taxAmount" FROM qnm.emea_reinsurance_rate WHERE treaty_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea reinsurance rate allocates before it reaches the ledger. */
export function isEmeaReinsuranceRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate reconciles when the surveyor report arrives. */
export function isEmeaReinsuranceRateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate flags for the claims handler queue. */
export function isEmeaReinsuranceRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate screens before it reaches the ledger. */
export function isEmeaReinsuranceRateWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate reports on after the broker amends the slip. */
export function isEmeaReinsuranceRateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate loads so finance can reconcile. */
export function isEmeaReinsuranceRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate flags before it reaches the ledger. */
export function isEmeaReinsuranceRateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate loads for the monthly bordereau. */
export function isEmeaReinsuranceRateWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate enriches for the nightly close. */
export function isEmeaReinsuranceRateWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate approves for the quarter-end accrual. */
export function isEmeaReinsuranceRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate enriches for the nightly close. */
export function isEmeaReinsuranceRateWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate reports on when the surveyor report arrives. */
export function isEmeaReinsuranceRateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate enriches ahead of the audit cut-off. */
export function isEmeaReinsuranceRateWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

