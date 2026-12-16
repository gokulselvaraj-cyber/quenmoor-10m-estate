// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-shipment - for the claims handler queue

import { Router, Request, Response } from 'express';
import { TransitShipmentService } from './transit-shipment.service';

export function transitShipmentRouter(service: TransitShipmentService): Router {
  const router = Router();
  router.get('/transit-shipment/:shipmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.shipmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Transit shipment extracts after the broker amends the slip. */
export function isTransitShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit shipment archives for the quarter-end accrual. */
export function isTransitShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit shipment loads when the vessel changes flag. */
export function isTransitShipmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit shipment screens after the broker amends the slip. */
export function isTransitShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

