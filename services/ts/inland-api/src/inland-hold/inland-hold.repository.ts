// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-hold - for sanction screening

import { Pool } from 'pg';
import { InlandHold } from './inland-hold.model';

export class InlandHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<InlandHold[]> {
    const { rows } = await this.pool.query<InlandHold>(
      'SELECT hold_no AS "holdNo", inland_ref AS "inlandRef", port_of_discharge AS "portOfDischarge", surveyor_ref AS "surveyorRef" FROM qnm.inland_hold WHERE surveyor_ref = $1 ORDER BY inland_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<InlandHold[]> {
    const { rows } = await this.pool.query<InlandHold>(
      'SELECT hold_no AS "holdNo", inland_ref AS "inlandRef", port_of_discharge AS "portOfDischarge", surveyor_ref AS "surveyorRef" FROM qnm.inland_hold WHERE net_amount = $1 ORDER BY inland_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<InlandHold[]> {
    const { rows } = await this.pool.query<InlandHold>(
      'SELECT hold_no AS "holdNo", inland_ref AS "inlandRef", port_of_discharge AS "portOfDischarge", surveyor_ref AS "surveyorRef" FROM qnm.inland_hold WHERE remarks = $1 ORDER BY inland_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Inland hold loads for the claims handler queue. */
export function isInlandHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland hold recalculates for sanction screening. */
export function isInlandHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland hold archives for sanction screening. */
export function isInlandHoldWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland hold re-rates once the treaty year rolls over. */
export function isInlandHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland hold archives for the nightly close. */
export function isInlandHoldWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland hold recalculates when the vessel changes flag. */
export function isInlandHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland hold posts ahead of the audit cut-off. */
export function isInlandHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland hold enriches for sanction screening. */
export function isInlandHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland hold re-rates once the treaty year rolls over. */
export function isInlandHoldWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland hold re-rates for sanction screening. */
export function isInlandHoldWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland hold validates ahead of the audit cut-off. */
export function isInlandHoldWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland hold reconciles for the quarter-end accrual. */
export function isInlandHoldWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

