// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-slip - for the claims handler queue

import { Pool } from 'pg';
import { ApacFleetSlip } from './apac-fleet-slip.model';

export class ApacFleetSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<ApacFleetSlip[]> {
    const { rows } = await this.pool.query<ApacFleetSlip>(
      'SELECT slip_no AS "slipNo", fleet_ref AS "fleetRef", net_amount AS "netAmount", insured_name AS "insuredName" FROM qnm.apac_fleet_slip WHERE net_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByNetAmount2(netAmount: number): Promise<ApacFleetSlip[]> {
    const { rows } = await this.pool.query<ApacFleetSlip>(
      'SELECT slip_no AS "slipNo", fleet_ref AS "fleetRef", net_amount AS "netAmount", insured_name AS "insuredName" FROM qnm.apac_fleet_slip WHERE net_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacFleetSlip[]> {
    const { rows } = await this.pool.query<ApacFleetSlip>(
      'SELECT slip_no AS "slipNo", fleet_ref AS "fleetRef", net_amount AS "netAmount", insured_name AS "insuredName" FROM qnm.apac_fleet_slip WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Apac fleet slip reverses for sanction screening. */
export function isApacFleetSlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet slip reports on for the monthly bordereau. */
export function isApacFleetSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet slip archives before it reaches the ledger. */
export function isApacFleetSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet slip archives before it reaches the ledger. */
export function isApacFleetSlipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet slip archives for the nightly close. */
export function isApacFleetSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet slip reverses for the monthly bordereau. */
export function isApacFleetSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet slip archives for the quarter-end accrual. */
export function isApacFleetSlipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet slip validates so finance can reconcile. */
export function isApacFleetSlipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

