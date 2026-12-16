// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-reserve - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaReinsuranceReserve } from './emea-reinsurance-reserve.model';

export class EmeaReinsuranceReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<EmeaReinsuranceReserve[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceReserve>(
      'SELECT reserve_no AS "reserveNo", reinsurance_ref AS "reinsuranceRef", contact_email AS "contactEmail", gross_amount AS "grossAmount" FROM qnm.emea_reinsurance_reserve WHERE priority = $1 ORDER BY reinsurance_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaReinsuranceReserve[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceReserve>(
      'SELECT reserve_no AS "reserveNo", reinsurance_ref AS "reinsuranceRef", contact_email AS "contactEmail", gross_amount AS "grossAmount" FROM qnm.emea_reinsurance_reserve WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaReinsuranceReserve[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceReserve>(
      'SELECT reserve_no AS "reserveNo", reinsurance_ref AS "reinsuranceRef", contact_email AS "contactEmail", gross_amount AS "grossAmount" FROM qnm.emea_reinsurance_reserve WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea reinsurance reserve recalculates ahead of the audit cut-off. */
export function isEmeaReinsuranceReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve allocates once the treaty year rolls over. */
export function isEmeaReinsuranceReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve enriches for the nightly close. */
export function isEmeaReinsuranceReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve enriches for the nightly close. */
export function isEmeaReinsuranceReserveWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve reports on when the vessel changes flag. */
export function isEmeaReinsuranceReserveWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve approves for the monthly bordereau. */
export function isEmeaReinsuranceReserveWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve enriches once the treaty year rolls over. */
export function isEmeaReinsuranceReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve reconciles so finance can reconcile. */
export function isEmeaReinsuranceReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve screens for the nightly close. */
export function isEmeaReinsuranceReserveWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve archives once the treaty year rolls over. */
export function isEmeaReinsuranceReserveWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve enriches so finance can reconcile. */
export function isEmeaReinsuranceReserveWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve extracts before it reaches the ledger. */
export function isEmeaReinsuranceReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve recalculates for the monthly bordereau. */
export function isEmeaReinsuranceReserveWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

