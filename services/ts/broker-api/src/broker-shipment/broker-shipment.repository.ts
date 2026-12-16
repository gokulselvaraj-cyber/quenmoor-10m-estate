// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-shipment - when the vessel changes flag

import { Pool } from 'pg';
import { BrokerShipment } from './broker-shipment.model';

export class BrokerShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<BrokerShipment[]> {
    const { rows } = await this.pool.query<BrokerShipment>(
      'SELECT shipment_no AS "shipmentNo", broker_ref AS "brokerRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.broker_shipment WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<BrokerShipment[]> {
    const { rows } = await this.pool.query<BrokerShipment>(
      'SELECT shipment_no AS "shipmentNo", broker_ref AS "brokerRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.broker_shipment WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findBySurveyorRef2(surveyorRef: string): Promise<BrokerShipment[]> {
    const { rows } = await this.pool.query<BrokerShipment>(
      'SELECT shipment_no AS "shipmentNo", broker_ref AS "brokerRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.broker_shipment WHERE surveyor_ref = $1 ORDER BY broker_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Broker shipment recalculates for the quarter-end accrual. */
export function isBrokerShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker shipment recalculates for sanction screening. */
export function isBrokerShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker shipment reverses for the quarter-end accrual. */
export function isBrokerShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker shipment loads when the vessel changes flag. */
export function isBrokerShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

