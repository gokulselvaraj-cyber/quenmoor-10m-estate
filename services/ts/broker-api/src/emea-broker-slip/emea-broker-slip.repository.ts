// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-slip - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaBrokerSlip } from './emea-broker-slip.model';

export class EmeaBrokerSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaBrokerSlip[]> {
    const { rows } = await this.pool.query<EmeaBrokerSlip>(
      'SELECT slip_no AS "slipNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", peril_code AS "perilCode" FROM qnm.emea_broker_slip WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaBrokerSlip[]> {
    const { rows } = await this.pool.query<EmeaBrokerSlip>(
      'SELECT slip_no AS "slipNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", peril_code AS "perilCode" FROM qnm.emea_broker_slip WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByGrossWeightKg2(grossWeightKg: number): Promise<EmeaBrokerSlip[]> {
    const { rows } = await this.pool.query<EmeaBrokerSlip>(
      'SELECT slip_no AS "slipNo", broker_ref AS "brokerRef", expiry_date AS "expiryDate", peril_code AS "perilCode" FROM qnm.emea_broker_slip WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Emea broker slip reverses once the treaty year rolls over. */
export function isEmeaBrokerSlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker slip loads ahead of the audit cut-off. */
export function isEmeaBrokerSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip re-rates when the surveyor report arrives. */
export function isEmeaBrokerSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker slip approves once the treaty year rolls over. */
export function isEmeaBrokerSlipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip validates for the nightly close. */
export function isEmeaBrokerSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker slip flags for sanction screening. */
export function isEmeaBrokerSlipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker slip approves when the surveyor report arrives. */
export function isEmeaBrokerSlipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip recalculates for the monthly bordereau. */
export function isEmeaBrokerSlipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker slip screens for the nightly close. */
export function isEmeaBrokerSlipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip validates when the surveyor report arrives. */
export function isEmeaBrokerSlipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker slip extracts once the treaty year rolls over. */
export function isEmeaBrokerSlipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

