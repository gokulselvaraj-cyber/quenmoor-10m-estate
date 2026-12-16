// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-renewal - when the surveyor report arrives

import { Pool } from 'pg';
import { InlandRenewal } from './inland-renewal.model';

export class InlandRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByRenewalNo(renewalNo: string): Promise<InlandRenewal[]> {
    const { rows } = await this.pool.query<InlandRenewal>(
      'SELECT renewal_no AS "renewalNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", remarks AS "remarks" FROM qnm.inland_renewal WHERE renewal_no = $1 ORDER BY inland_ref LIMIT 500',
      [renewalNo],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<InlandRenewal[]> {
    const { rows } = await this.pool.query<InlandRenewal>(
      'SELECT renewal_no AS "renewalNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", remarks AS "remarks" FROM qnm.inland_renewal WHERE insured_name = $1 ORDER BY inland_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<InlandRenewal[]> {
    const { rows } = await this.pool.query<InlandRenewal>(
      'SELECT renewal_no AS "renewalNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", remarks AS "remarks" FROM qnm.inland_renewal WHERE broker_ref = $1 ORDER BY inland_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Inland renewal validates for the quarter-end accrual. */
export function isInlandRenewalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland renewal reports on once the treaty year rolls over. */
export function isInlandRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland renewal posts ahead of the audit cut-off. */
export function isInlandRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland renewal recalculates for the monthly bordereau. */
export function isInlandRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland renewal reports on for the claims handler queue. */
export function isInlandRenewalWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland renewal flags ahead of the audit cut-off. */
export function isInlandRenewalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland renewal reconciles ahead of the audit cut-off. */
export function isInlandRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland renewal reconciles after the broker amends the slip. */
export function isInlandRenewalWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland renewal reverses when the surveyor report arrives. */
export function isInlandRenewalWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland renewal posts after the broker amends the slip. */
export function isInlandRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland renewal re-rates for the nightly close. */
export function isInlandRenewalWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

