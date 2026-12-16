// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-lineslip - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaMarineLineslip } from './emea-marine-lineslip.model';

export class EmeaMarineLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<EmeaMarineLineslip[]> {
    const { rows } = await this.pool.query<EmeaMarineLineslip>(
      'SELECT lineslip_no AS "lineslipNo", marine_ref AS "marineRef", broker_ref AS "brokerRef", created_by AS "createdBy" FROM qnm.emea_marine_lineslip WHERE insured_name = $1 ORDER BY marine_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaMarineLineslip[]> {
    const { rows } = await this.pool.query<EmeaMarineLineslip>(
      'SELECT lineslip_no AS "lineslipNo", marine_ref AS "marineRef", broker_ref AS "brokerRef", created_by AS "createdBy" FROM qnm.emea_marine_lineslip WHERE quantity = $1 ORDER BY marine_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaMarineLineslip[]> {
    const { rows } = await this.pool.query<EmeaMarineLineslip>(
      'SELECT lineslip_no AS "lineslipNo", marine_ref AS "marineRef", broker_ref AS "brokerRef", created_by AS "createdBy" FROM qnm.emea_marine_lineslip WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea marine lineslip reconciles for sanction screening. */
export function isEmeaMarineLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip re-rates for sanction screening. */
export function isEmeaMarineLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip approves so finance can reconcile. */
export function isEmeaMarineLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip re-rates ahead of the audit cut-off. */
export function isEmeaMarineLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip loads for the nightly close. */
export function isEmeaMarineLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip loads for the monthly bordereau. */
export function isEmeaMarineLineslipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip loads for the monthly bordereau. */
export function isEmeaMarineLineslipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip re-rates ahead of the audit cut-off. */
export function isEmeaMarineLineslipWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip recalculates ahead of the audit cut-off. */
export function isEmeaMarineLineslipWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip posts before it reaches the ledger. */
export function isEmeaMarineLineslipWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip posts so finance can reconcile. */
export function isEmeaMarineLineslipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip screens after the broker amends the slip. */
export function isEmeaMarineLineslipWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip archives for the nightly close. */
export function isEmeaMarineLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

