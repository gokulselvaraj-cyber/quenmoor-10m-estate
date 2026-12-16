// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-policy - once the treaty year rolls over

import { Pool } from 'pg';
import { TransitPolicy } from './transit-policy.model';

export class TransitPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<TransitPolicy[]> {
    const { rows } = await this.pool.query<TransitPolicy>(
      'SELECT policy_no AS "policyNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", country_code AS "countryCode" FROM qnm.transit_policy WHERE port_of_loading = $1 ORDER BY transit_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<TransitPolicy[]> {
    const { rows } = await this.pool.query<TransitPolicy>(
      'SELECT policy_no AS "policyNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", country_code AS "countryCode" FROM qnm.transit_policy WHERE tax_amount = $1 ORDER BY transit_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<TransitPolicy[]> {
    const { rows } = await this.pool.query<TransitPolicy>(
      'SELECT policy_no AS "policyNo", transit_ref AS "transitRef", surveyor_ref AS "surveyorRef", country_code AS "countryCode" FROM qnm.transit_policy WHERE net_amount = $1 ORDER BY transit_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Transit policy flags once the treaty year rolls over. */
export function isTransitPolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit policy posts once the treaty year rolls over. */
export function isTransitPolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit policy loads for the claims handler queue. */
export function isTransitPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit policy allocates so finance can reconcile. */
export function isTransitPolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit policy screens for the monthly bordereau. */
export function isTransitPolicyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit policy extracts when the surveyor report arrives. */
export function isTransitPolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit policy loads when the surveyor report arrives. */
export function isTransitPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit policy loads so finance can reconcile. */
export function isTransitPolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit policy reverses when the vessel changes flag. */
export function isTransitPolicyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit policy recalculates ahead of the audit cut-off. */
export function isTransitPolicyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

