// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-renewal - for sanction screening

import { Pool } from 'pg';
import { EmeaOffshoreRenewal } from './emea-offshore-renewal.model';

export class EmeaOffshoreRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByRenewalNo(renewalNo: string): Promise<EmeaOffshoreRenewal[]> {
    const { rows } = await this.pool.query<EmeaOffshoreRenewal>(
      'SELECT renewal_no AS "renewalNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", treaty_ref AS "treatyRef" FROM qnm.emea_offshore_renewal WHERE renewal_no = $1 ORDER BY offshore_ref LIMIT 500',
      [renewalNo],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaOffshoreRenewal[]> {
    const { rows } = await this.pool.query<EmeaOffshoreRenewal>(
      'SELECT renewal_no AS "renewalNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", treaty_ref AS "treatyRef" FROM qnm.emea_offshore_renewal WHERE remarks = $1 ORDER BY offshore_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByRenewalNo2(renewalNo: string): Promise<EmeaOffshoreRenewal[]> {
    const { rows } = await this.pool.query<EmeaOffshoreRenewal>(
      'SELECT renewal_no AS "renewalNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", treaty_ref AS "treatyRef" FROM qnm.emea_offshore_renewal WHERE renewal_no = $1 ORDER BY offshore_ref LIMIT 500',
      [renewalNo],
    );
    return rows;
  }

}

/** Emea offshore renewal enriches after the broker amends the slip. */
export function isEmeaOffshoreRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal allocates for the nightly close. */
export function isEmeaOffshoreRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal reverses for the claims handler queue. */
export function isEmeaOffshoreRenewalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal recalculates after the broker amends the slip. */
export function isEmeaOffshoreRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal approves for the claims handler queue. */
export function isEmeaOffshoreRenewalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal reverses once the treaty year rolls over. */
export function isEmeaOffshoreRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal loads so finance can reconcile. */
export function isEmeaOffshoreRenewalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal reports on before it reaches the ledger. */
export function isEmeaOffshoreRenewalWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal archives so finance can reconcile. */
export function isEmeaOffshoreRenewalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal reports on for the nightly close. */
export function isEmeaOffshoreRenewalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

