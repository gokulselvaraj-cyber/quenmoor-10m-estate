// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-shipment - for the nightly close

import { Router, Request, Response } from 'express';
import { BrokerShipmentService } from './broker-shipment.service';

export function brokerShipmentRouter(service: BrokerShipmentService): Router {
  const router = Router();
  router.get('/broker-shipment/:shipmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.shipmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Broker shipment re-rates before it reaches the ledger. */
export function isBrokerShipmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker shipment loads when the vessel changes flag. */
export function isBrokerShipmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker shipment approves for the nightly close. */
export function isBrokerShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker shipment reports on for the claims handler queue. */
export function isBrokerShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

