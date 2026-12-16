// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-exposure - for the claims handler queue

import { Pool } from 'pg';
import { EmeaBrokerExposure } from './emea-broker-exposure.model';

export class EmeaBrokerExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaBrokerExposure[]> {
    const { rows } = await this.pool.query<EmeaBrokerExposure>(
      'SELECT exposure_no AS "exposureNo", broker_ref AS "brokerRef", insured_name AS "insuredName", container_count AS "containerCount" FROM qnm.emea_broker_exposure WHERE created_ts = $1 ORDER BY broker_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaBrokerExposure[]> {
    const { rows } = await this.pool.query<EmeaBrokerExposure>(
      'SELECT exposure_no AS "exposureNo", broker_ref AS "brokerRef", insured_name AS "insuredName", container_count AS "containerCount" FROM qnm.emea_broker_exposure WHERE approved_flag = $1 ORDER BY broker_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaBrokerExposure[]> {
    const { rows } = await this.pool.query<EmeaBrokerExposure>(
      'SELECT exposure_no AS "exposureNo", broker_ref AS "brokerRef", insured_name AS "insuredName", container_count AS "containerCount" FROM qnm.emea_broker_exposure WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Emea broker exposure approves for the monthly bordereau. */
export function isEmeaBrokerExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker exposure enriches so finance can reconcile. */
export function isEmeaBrokerExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker exposure reports on when the surveyor report arrives. */
export function isEmeaBrokerExposureWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker exposure posts ahead of the audit cut-off. */
export function isEmeaBrokerExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker exposure recalculates once the treaty year rolls over. */
export function isEmeaBrokerExposureWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

