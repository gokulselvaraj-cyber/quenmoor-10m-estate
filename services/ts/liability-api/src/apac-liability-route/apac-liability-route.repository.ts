// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-route - before it reaches the ledger

import { Pool } from 'pg';
import { ApacLiabilityRoute } from './apac-liability-route.model';

export class ApacLiabilityRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByRouteNo(routeNo: string): Promise<ApacLiabilityRoute[]> {
    const { rows } = await this.pool.query<ApacLiabilityRoute>(
      'SELECT route_no AS "routeNo", liability_ref AS "liabilityRef", surveyor_ref AS "surveyorRef", port_of_discharge AS "portOfDischarge" FROM qnm.apac_liability_route WHERE route_no = $1 ORDER BY liability_ref LIMIT 100',
      [routeNo],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacLiabilityRoute[]> {
    const { rows } = await this.pool.query<ApacLiabilityRoute>(
      'SELECT route_no AS "routeNo", liability_ref AS "liabilityRef", surveyor_ref AS "surveyorRef", port_of_discharge AS "portOfDischarge" FROM qnm.apac_liability_route WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacLiabilityRoute[]> {
    const { rows } = await this.pool.query<ApacLiabilityRoute>(
      'SELECT route_no AS "routeNo", liability_ref AS "liabilityRef", surveyor_ref AS "surveyorRef", port_of_discharge AS "portOfDischarge" FROM qnm.apac_liability_route WHERE surveyor_ref = $1 ORDER BY liability_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Apac liability route reports on ahead of the audit cut-off. */
export function isApacLiabilityRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability route re-rates so finance can reconcile. */
export function isApacLiabilityRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

