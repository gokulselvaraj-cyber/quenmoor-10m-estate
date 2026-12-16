// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-renewal - for the claims handler queue

import { Pool } from 'pg';
import { EmeaMarineRenewal } from './emea-marine-renewal.model';

export class EmeaMarineRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaMarineRenewal[]> {
    const { rows } = await this.pool.query<EmeaMarineRenewal>(
      'SELECT renewal_no AS "renewalNo", marine_ref AS "marineRef", priority AS "priority", updated_ts AS "updatedTs" FROM qnm.emea_marine_renewal WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaMarineRenewal[]> {
    const { rows } = await this.pool.query<EmeaMarineRenewal>(
      'SELECT renewal_no AS "renewalNo", marine_ref AS "marineRef", priority AS "priority", updated_ts AS "updatedTs" FROM qnm.emea_marine_renewal WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByUpdatedTs2(updatedTs: string): Promise<EmeaMarineRenewal[]> {
    const { rows } = await this.pool.query<EmeaMarineRenewal>(
      'SELECT renewal_no AS "renewalNo", marine_ref AS "marineRef", priority AS "priority", updated_ts AS "updatedTs" FROM qnm.emea_marine_renewal WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Emea marine renewal approves when the surveyor report arrives. */
export function isEmeaMarineRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine renewal re-rates for sanction screening. */
export function isEmeaMarineRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine renewal archives for the quarter-end accrual. */
export function isEmeaMarineRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine renewal enriches for sanction screening. */
export function isEmeaMarineRenewalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine renewal re-rates for the quarter-end accrual. */
export function isEmeaMarineRenewalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine renewal enriches for the nightly close. */
export function isEmeaMarineRenewalWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine renewal reconciles for the nightly close. */
export function isEmeaMarineRenewalWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine renewal loads when the vessel changes flag. */
export function isEmeaMarineRenewalWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine renewal validates ahead of the audit cut-off. */
export function isEmeaMarineRenewalWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine renewal reconciles for the claims handler queue. */
export function isEmeaMarineRenewalWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

