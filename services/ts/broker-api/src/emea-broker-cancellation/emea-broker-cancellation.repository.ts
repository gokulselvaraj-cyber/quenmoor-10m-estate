// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-cancellation - so finance can reconcile

import { Pool } from 'pg';
import { EmeaBrokerCancellation } from './emea-broker-cancellation.model';

export class EmeaBrokerCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaBrokerCancellation[]> {
    const { rows } = await this.pool.query<EmeaBrokerCancellation>(
      'SELECT cancellation_no AS "cancellationNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", remarks AS "remarks" FROM qnm.emea_broker_cancellation WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaBrokerCancellation[]> {
    const { rows } = await this.pool.query<EmeaBrokerCancellation>(
      'SELECT cancellation_no AS "cancellationNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", remarks AS "remarks" FROM qnm.emea_broker_cancellation WHERE remarks = $1 ORDER BY broker_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<EmeaBrokerCancellation[]> {
    const { rows } = await this.pool.query<EmeaBrokerCancellation>(
      'SELECT cancellation_no AS "cancellationNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", remarks AS "remarks" FROM qnm.emea_broker_cancellation WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea broker cancellation screens for the nightly close. */
export function isEmeaBrokerCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation reconciles so finance can reconcile. */
export function isEmeaBrokerCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation flags for the nightly close. */
export function isEmeaBrokerCancellationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation archives after the broker amends the slip. */
export function isEmeaBrokerCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation reconciles for the monthly bordereau. */
export function isEmeaBrokerCancellationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker cancellation allocates so finance can reconcile. */
export function isEmeaBrokerCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

