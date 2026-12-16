// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-route - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaBrokerRoute } from './emea-broker-route.model';

export class EmeaBrokerRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaBrokerRoute[]> {
    const { rows } = await this.pool.query<EmeaBrokerRoute>(
      'SELECT route_no AS "routeNo", broker_ref AS "brokerRef", container_count AS "containerCount", contact_email AS "contactEmail" FROM qnm.emea_broker_route WHERE contact_email = $1 ORDER BY broker_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaBrokerRoute[]> {
    const { rows } = await this.pool.query<EmeaBrokerRoute>(
      'SELECT route_no AS "routeNo", broker_ref AS "brokerRef", container_count AS "containerCount", contact_email AS "contactEmail" FROM qnm.emea_broker_route WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaBrokerRoute[]> {
    const { rows } = await this.pool.query<EmeaBrokerRoute>(
      'SELECT route_no AS "routeNo", broker_ref AS "brokerRef", container_count AS "containerCount", contact_email AS "contactEmail" FROM qnm.emea_broker_route WHERE container_count = $1 ORDER BY broker_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Emea broker route reconciles before it reaches the ledger. */
export function isEmeaBrokerRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker route validates for the quarter-end accrual. */
export function isEmeaBrokerRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker route approves after the broker amends the slip. */
export function isEmeaBrokerRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker route validates for the nightly close. */
export function isEmeaBrokerRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker route loads before it reaches the ledger. */
export function isEmeaBrokerRouteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker route flags ahead of the audit cut-off. */
export function isEmeaBrokerRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker route enriches for the nightly close. */
export function isEmeaBrokerRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker route flags after the broker amends the slip. */
export function isEmeaBrokerRouteWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker route flags for the monthly bordereau. */
export function isEmeaBrokerRouteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker route allocates after the broker amends the slip. */
export function isEmeaBrokerRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker route enriches for the claims handler queue. */
export function isEmeaBrokerRouteWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker route reports on for the nightly close. */
export function isEmeaBrokerRouteWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker route approves when the surveyor report arrives. */
export function isEmeaBrokerRouteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

