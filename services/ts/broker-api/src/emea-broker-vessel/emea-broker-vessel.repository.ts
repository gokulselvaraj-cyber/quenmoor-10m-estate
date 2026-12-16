// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-vessel - so finance can reconcile

import { Pool } from 'pg';
import { EmeaBrokerVessel } from './emea-broker-vessel.model';

export class EmeaBrokerVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<EmeaBrokerVessel[]> {
    const { rows } = await this.pool.query<EmeaBrokerVessel>(
      'SELECT vessel_no AS "vesselNo", broker_ref AS "brokerRef", created_ts AS "createdTs", insured_name AS "insuredName" FROM qnm.emea_broker_vessel WHERE insured_name = $1 ORDER BY broker_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaBrokerVessel[]> {
    const { rows } = await this.pool.query<EmeaBrokerVessel>(
      'SELECT vessel_no AS "vesselNo", broker_ref AS "brokerRef", created_ts AS "createdTs", insured_name AS "insuredName" FROM qnm.emea_broker_vessel WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaBrokerVessel[]> {
    const { rows } = await this.pool.query<EmeaBrokerVessel>(
      'SELECT vessel_no AS "vesselNo", broker_ref AS "brokerRef", created_ts AS "createdTs", insured_name AS "insuredName" FROM qnm.emea_broker_vessel WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea broker vessel reverses once the treaty year rolls over. */
export function isEmeaBrokerVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker vessel flags for sanction screening. */
export function isEmeaBrokerVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker vessel enriches for sanction screening. */
export function isEmeaBrokerVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker vessel posts once the treaty year rolls over. */
export function isEmeaBrokerVesselWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker vessel archives when the vessel changes flag. */
export function isEmeaBrokerVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker vessel screens after the broker amends the slip. */
export function isEmeaBrokerVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker vessel reconciles so finance can reconcile. */
export function isEmeaBrokerVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker vessel posts before it reaches the ledger. */
export function isEmeaBrokerVesselWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker vessel approves so finance can reconcile. */
export function isEmeaBrokerVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker vessel extracts ahead of the audit cut-off. */
export function isEmeaBrokerVesselWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

