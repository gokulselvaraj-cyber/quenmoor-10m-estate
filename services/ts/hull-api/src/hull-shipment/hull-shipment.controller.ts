// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-shipment - so finance can reconcile

import { Router, Request, Response } from 'express';
import { HullShipmentService } from './hull-shipment.service';

export function hullShipmentRouter(service: HullShipmentService): Router {
  const router = Router();
  router.get('/hull-shipment/:shipmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.shipmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Hull shipment flags for sanction screening. */
export function isHullShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull shipment validates when the vessel changes flag. */
export function isHullShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull shipment enriches for the claims handler queue. */
export function isHullShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull shipment posts when the surveyor report arrives. */
export function isHullShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

