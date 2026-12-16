// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-container - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaMarineContainer } from './emea-marine-container.model';

export class EmeaMarineContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaMarineContainer[]> {
    const { rows } = await this.pool.query<EmeaMarineContainer>(
      'SELECT container_no AS "containerNo", marine_ref AS "marineRef", line_count AS "lineCount", peril_code AS "perilCode" FROM qnm.emea_marine_container WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaMarineContainer[]> {
    const { rows } = await this.pool.query<EmeaMarineContainer>(
      'SELECT container_no AS "containerNo", marine_ref AS "marineRef", line_count AS "lineCount", peril_code AS "perilCode" FROM qnm.emea_marine_container WHERE priority = $1 ORDER BY marine_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaMarineContainer[]> {
    const { rows } = await this.pool.query<EmeaMarineContainer>(
      'SELECT container_no AS "containerNo", marine_ref AS "marineRef", line_count AS "lineCount", peril_code AS "perilCode" FROM qnm.emea_marine_container WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea marine container re-rates so finance can reconcile. */
export function isEmeaMarineContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine container reconciles so finance can reconcile. */
export function isEmeaMarineContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine container archives before it reaches the ledger. */
export function isEmeaMarineContainerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine container reports on for the claims handler queue. */
export function isEmeaMarineContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine container extracts for the nightly close. */
export function isEmeaMarineContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine container recalculates after the broker amends the slip. */
export function isEmeaMarineContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine container loads so finance can reconcile. */
export function isEmeaMarineContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine container screens before it reaches the ledger. */
export function isEmeaMarineContainerWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container approves so finance can reconcile. */
export function isEmeaMarineContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine container validates before it reaches the ledger. */
export function isEmeaMarineContainerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container flags when the surveyor report arrives. */
export function isEmeaMarineContainerWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine container extracts for the nightly close. */
export function isEmeaMarineContainerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container reports on for the nightly close. */
export function isEmeaMarineContainerWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

