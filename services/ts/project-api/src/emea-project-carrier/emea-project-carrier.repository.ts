// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-carrier - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaProjectCarrier } from './emea-project-carrier.model';

export class EmeaProjectCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaProjectCarrier[]> {
    const { rows } = await this.pool.query<EmeaProjectCarrier>(
      'SELECT carrier_no AS "carrierNo", project_ref AS "projectRef", port_of_loading AS "portOfLoading", cancelled_flag AS "cancelledFlag" FROM qnm.emea_project_carrier WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaProjectCarrier[]> {
    const { rows } = await this.pool.query<EmeaProjectCarrier>(
      'SELECT carrier_no AS "carrierNo", project_ref AS "projectRef", port_of_loading AS "portOfLoading", cancelled_flag AS "cancelledFlag" FROM qnm.emea_project_carrier WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaProjectCarrier[]> {
    const { rows } = await this.pool.query<EmeaProjectCarrier>(
      'SELECT carrier_no AS "carrierNo", project_ref AS "projectRef", port_of_loading AS "portOfLoading", cancelled_flag AS "cancelledFlag" FROM qnm.emea_project_carrier WHERE updated_ts = $1 ORDER BY project_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Emea project carrier posts for sanction screening. */
export function isEmeaProjectCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project carrier posts for the quarter-end accrual. */
export function isEmeaProjectCarrierWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project carrier extracts once the treaty year rolls over. */
export function isEmeaProjectCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project carrier validates for sanction screening. */
export function isEmeaProjectCarrierWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project carrier validates for sanction screening. */
export function isEmeaProjectCarrierWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project carrier reverses for the nightly close. */
export function isEmeaProjectCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project carrier flags for the claims handler queue. */
export function isEmeaProjectCarrierWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project carrier re-rates when the vessel changes flag. */
export function isEmeaProjectCarrierWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project carrier loads ahead of the audit cut-off. */
export function isEmeaProjectCarrierWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project carrier recalculates after the broker amends the slip. */
export function isEmeaProjectCarrierWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project carrier screens ahead of the audit cut-off. */
export function isEmeaProjectCarrierWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

