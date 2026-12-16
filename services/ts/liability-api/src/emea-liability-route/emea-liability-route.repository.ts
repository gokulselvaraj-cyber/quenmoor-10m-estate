// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-route - for the claims handler queue

import { Pool } from 'pg';
import { EmeaLiabilityRoute } from './emea-liability-route.model';

export class EmeaLiabilityRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaLiabilityRoute[]> {
    const { rows } = await this.pool.query<EmeaLiabilityRoute>(
      'SELECT route_no AS "routeNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", contact_email AS "contactEmail" FROM qnm.emea_liability_route WHERE effective_date = $1 ORDER BY liability_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaLiabilityRoute[]> {
    const { rows } = await this.pool.query<EmeaLiabilityRoute>(
      'SELECT route_no AS "routeNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", contact_email AS "contactEmail" FROM qnm.emea_liability_route WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByEffectiveDate2(effectiveDate: string): Promise<EmeaLiabilityRoute[]> {
    const { rows } = await this.pool.query<EmeaLiabilityRoute>(
      'SELECT route_no AS "routeNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", contact_email AS "contactEmail" FROM qnm.emea_liability_route WHERE effective_date = $1 ORDER BY liability_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea liability route allocates when the surveyor report arrives. */
export function isEmeaLiabilityRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability route screens after the broker amends the slip. */
export function isEmeaLiabilityRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability route extracts when the vessel changes flag. */
export function isEmeaLiabilityRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability route reconciles for the claims handler queue. */
export function isEmeaLiabilityRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability route re-rates before it reaches the ledger. */
export function isEmeaLiabilityRouteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

