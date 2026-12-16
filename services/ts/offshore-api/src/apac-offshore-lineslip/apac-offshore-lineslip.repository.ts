// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-lineslip - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacOffshoreLineslip } from './apac-offshore-lineslip.model';

export class ApacOffshoreLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<ApacOffshoreLineslip[]> {
    const { rows } = await this.pool.query<ApacOffshoreLineslip>(
      'SELECT lineslip_no AS "lineslipNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", container_count AS "containerCount" FROM qnm.apac_offshore_lineslip WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacOffshoreLineslip[]> {
    const { rows } = await this.pool.query<ApacOffshoreLineslip>(
      'SELECT lineslip_no AS "lineslipNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", container_count AS "containerCount" FROM qnm.apac_offshore_lineslip WHERE container_count = $1 ORDER BY offshore_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacOffshoreLineslip[]> {
    const { rows } = await this.pool.query<ApacOffshoreLineslip>(
      'SELECT lineslip_no AS "lineslipNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", container_count AS "containerCount" FROM qnm.apac_offshore_lineslip WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Apac offshore lineslip approves when the surveyor report arrives. */
export function isApacOffshoreLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip reports on for sanction screening. */
export function isApacOffshoreLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip enriches for sanction screening. */
export function isApacOffshoreLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip approves once the treaty year rolls over. */
export function isApacOffshoreLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip enriches when the vessel changes flag. */
export function isApacOffshoreLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip enriches for the monthly bordereau. */
export function isApacOffshoreLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip reports on when the surveyor report arrives. */
export function isApacOffshoreLineslipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip flags for the monthly bordereau. */
export function isApacOffshoreLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip archives when the vessel changes flag. */
export function isApacOffshoreLineslipWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip archives for the quarter-end accrual. */
export function isApacOffshoreLineslipWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip screens for the claims handler queue. */
export function isApacOffshoreLineslipWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip reports on before it reaches the ledger. */
export function isApacOffshoreLineslipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore lineslip flags for the nightly close. */
export function isApacOffshoreLineslipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

