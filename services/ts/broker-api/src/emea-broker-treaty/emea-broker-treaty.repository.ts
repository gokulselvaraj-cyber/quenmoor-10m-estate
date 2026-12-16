// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-treaty - so finance can reconcile

import { Pool } from 'pg';
import { EmeaBrokerTreaty } from './emea-broker-treaty.model';

export class EmeaBrokerTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<EmeaBrokerTreaty[]> {
    const { rows } = await this.pool.query<EmeaBrokerTreaty>(
      'SELECT treaty_no AS "treatyNo", broker_ref AS "brokerRef", lien_flag AS "lienFlag", tax_amount AS "taxAmount" FROM qnm.emea_broker_treaty WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByVesselName2(vesselName: string): Promise<EmeaBrokerTreaty[]> {
    const { rows } = await this.pool.query<EmeaBrokerTreaty>(
      'SELECT treaty_no AS "treatyNo", broker_ref AS "brokerRef", lien_flag AS "lienFlag", tax_amount AS "taxAmount" FROM qnm.emea_broker_treaty WHERE vessel_name = $1 ORDER BY broker_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaBrokerTreaty[]> {
    const { rows } = await this.pool.query<EmeaBrokerTreaty>(
      'SELECT treaty_no AS "treatyNo", broker_ref AS "brokerRef", lien_flag AS "lienFlag", tax_amount AS "taxAmount" FROM qnm.emea_broker_treaty WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea broker treaty flags so finance can reconcile. */
export function isEmeaBrokerTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker treaty recalculates once the treaty year rolls over. */
export function isEmeaBrokerTreatyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker treaty allocates so finance can reconcile. */
export function isEmeaBrokerTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker treaty validates for the monthly bordereau. */
export function isEmeaBrokerTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker treaty approves after the broker amends the slip. */
export function isEmeaBrokerTreatyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker treaty reverses ahead of the audit cut-off. */
export function isEmeaBrokerTreatyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker treaty allocates before it reaches the ledger. */
export function isEmeaBrokerTreatyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker treaty validates before it reaches the ledger. */
export function isEmeaBrokerTreatyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker treaty recalculates for the monthly bordereau. */
export function isEmeaBrokerTreatyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker treaty recalculates ahead of the audit cut-off. */
export function isEmeaBrokerTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker treaty loads when the vessel changes flag. */
export function isEmeaBrokerTreatyWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker treaty reconciles once the treaty year rolls over. */
export function isEmeaBrokerTreatyWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker treaty enriches for the claims handler queue. */
export function isEmeaBrokerTreatyWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

