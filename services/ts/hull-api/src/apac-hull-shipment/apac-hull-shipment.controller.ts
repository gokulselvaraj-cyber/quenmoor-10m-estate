// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-shipment - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { ApacHullShipmentService } from './apac-hull-shipment.service';

export function apacHullShipmentRouter(service: ApacHullShipmentService): Router {
  const router = Router();
  router.get('/apac-hull-shipment/:shipmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.shipmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac hull shipment reports on once the treaty year rolls over. */
export function isApacHullShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull shipment reports on when the surveyor report arrives. */
export function isApacHullShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull shipment allocates so finance can reconcile. */
export function isApacHullShipmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull shipment screens for sanction screening. */
export function isApacHullShipmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

