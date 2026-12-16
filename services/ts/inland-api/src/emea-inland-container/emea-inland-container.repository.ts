// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-container - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaInlandContainer } from './emea-inland-container.model';

export class EmeaInlandContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<EmeaInlandContainer[]> {
    const { rows } = await this.pool.query<EmeaInlandContainer>(
      'SELECT container_no AS "containerNo", inland_ref AS "inlandRef", line_count AS "lineCount", peril_code AS "perilCode" FROM qnm.emea_inland_container WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaInlandContainer[]> {
    const { rows } = await this.pool.query<EmeaInlandContainer>(
      'SELECT container_no AS "containerNo", inland_ref AS "inlandRef", line_count AS "lineCount", peril_code AS "perilCode" FROM qnm.emea_inland_container WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaInlandContainer[]> {
    const { rows } = await this.pool.query<EmeaInlandContainer>(
      'SELECT container_no AS "containerNo", inland_ref AS "inlandRef", line_count AS "lineCount", peril_code AS "perilCode" FROM qnm.emea_inland_container WHERE net_amount = $1 ORDER BY inland_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Emea inland container flags when the vessel changes flag. */
export function isEmeaInlandContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland container screens ahead of the audit cut-off. */
export function isEmeaInlandContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container reconciles for the nightly close. */
export function isEmeaInlandContainerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container enriches when the surveyor report arrives. */
export function isEmeaInlandContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container screens once the treaty year rolls over. */
export function isEmeaInlandContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland container screens for sanction screening. */
export function isEmeaInlandContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container approves when the surveyor report arrives. */
export function isEmeaInlandContainerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland container reverses for sanction screening. */
export function isEmeaInlandContainerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland container validates when the vessel changes flag. */
export function isEmeaInlandContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland container loads once the treaty year rolls over. */
export function isEmeaInlandContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container enriches for the claims handler queue. */
export function isEmeaInlandContainerWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland container reverses for sanction screening. */
export function isEmeaInlandContainerWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland container loads ahead of the audit cut-off. */
export function isEmeaInlandContainerWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland container reverses when the surveyor report arrives. */
export function isEmeaInlandContainerWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

