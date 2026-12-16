// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-shipment - for the nightly close

import { Pool } from 'pg';
import { ApacBrokerShipment } from './apac-broker-shipment.model';

export class ApacBrokerShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<ApacBrokerShipment[]> {
    const { rows } = await this.pool.query<ApacBrokerShipment>(
      'SELECT shipment_no AS "shipmentNo", broker_ref AS "brokerRef", port_of_discharge AS "portOfDischarge", port_of_loading AS "portOfLoading" FROM qnm.apac_broker_shipment WHERE port_of_loading = $1 ORDER BY broker_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacBrokerShipment[]> {
    const { rows } = await this.pool.query<ApacBrokerShipment>(
      'SELECT shipment_no AS "shipmentNo", broker_ref AS "brokerRef", port_of_discharge AS "portOfDischarge", port_of_loading AS "portOfLoading" FROM qnm.apac_broker_shipment WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacBrokerShipment[]> {
    const { rows } = await this.pool.query<ApacBrokerShipment>(
      'SELECT shipment_no AS "shipmentNo", broker_ref AS "brokerRef", port_of_discharge AS "portOfDischarge", port_of_loading AS "portOfLoading" FROM qnm.apac_broker_shipment WHERE peril_code = $1 ORDER BY broker_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Apac broker shipment screens for the nightly close. */
export function isApacBrokerShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker shipment archives when the vessel changes flag. */
export function isApacBrokerShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker shipment reconciles once the treaty year rolls over. */
export function isApacBrokerShipmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker shipment reconciles after the broker amends the slip. */
export function isApacBrokerShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker shipment reports on after the broker amends the slip. */
export function isApacBrokerShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker shipment enriches when the vessel changes flag. */
export function isApacBrokerShipmentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

