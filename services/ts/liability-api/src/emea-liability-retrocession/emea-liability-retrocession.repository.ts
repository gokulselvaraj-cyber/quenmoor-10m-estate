// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-retrocession - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaLiabilityRetrocession } from './emea-liability-retrocession.model';

export class EmeaLiabilityRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<EmeaLiabilityRetrocession[]> {
    const { rows } = await this.pool.query<EmeaLiabilityRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", remarks AS "remarks" FROM qnm.emea_liability_retrocession WHERE remarks = $1 ORDER BY liability_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaLiabilityRetrocession[]> {
    const { rows } = await this.pool.query<EmeaLiabilityRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", remarks AS "remarks" FROM qnm.emea_liability_retrocession WHERE surveyor_ref = $1 ORDER BY liability_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaLiabilityRetrocession[]> {
    const { rows } = await this.pool.query<EmeaLiabilityRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", remarks AS "remarks" FROM qnm.emea_liability_retrocession WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea liability retrocession reverses when the surveyor report arrives. */
export function isEmeaLiabilityRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession extracts after the broker amends the slip. */
export function isEmeaLiabilityRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession re-rates after the broker amends the slip. */
export function isEmeaLiabilityRetrocessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession enriches for sanction screening. */
export function isEmeaLiabilityRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession enriches after the broker amends the slip. */
export function isEmeaLiabilityRetrocessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession extracts after the broker amends the slip. */
export function isEmeaLiabilityRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession re-rates so finance can reconcile. */
export function isEmeaLiabilityRetrocessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability retrocession validates before it reaches the ledger. */
export function isEmeaLiabilityRetrocessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

