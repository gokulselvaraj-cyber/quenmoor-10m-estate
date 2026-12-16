// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-instalment - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaBrokerInstalment } from './emea-broker-instalment.model';

export class EmeaBrokerInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaBrokerInstalment[]> {
    const { rows } = await this.pool.query<EmeaBrokerInstalment>(
      'SELECT instalment_no AS "instalmentNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", status_code AS "statusCode" FROM qnm.emea_broker_instalment WHERE rate_pct = $1 ORDER BY broker_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaBrokerInstalment[]> {
    const { rows } = await this.pool.query<EmeaBrokerInstalment>(
      'SELECT instalment_no AS "instalmentNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", status_code AS "statusCode" FROM qnm.emea_broker_instalment WHERE container_count = $1 ORDER BY broker_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaBrokerInstalment[]> {
    const { rows } = await this.pool.query<EmeaBrokerInstalment>(
      'SELECT instalment_no AS "instalmentNo", broker_ref AS "brokerRef", contact_email AS "contactEmail", status_code AS "statusCode" FROM qnm.emea_broker_instalment WHERE contact_email = $1 ORDER BY broker_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea broker instalment screens for the nightly close. */
export function isEmeaBrokerInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker instalment recalculates so finance can reconcile. */
export function isEmeaBrokerInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker instalment screens once the treaty year rolls over. */
export function isEmeaBrokerInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker instalment archives for sanction screening. */
export function isEmeaBrokerInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker instalment reverses so finance can reconcile. */
export function isEmeaBrokerInstalmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker instalment posts for sanction screening. */
export function isEmeaBrokerInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker instalment posts when the vessel changes flag. */
export function isEmeaBrokerInstalmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker instalment archives once the treaty year rolls over. */
export function isEmeaBrokerInstalmentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

