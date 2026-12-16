// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-shipment - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaProjectShipmentService } from './emea-project-shipment.service';

export function emeaProjectShipmentRouter(service: EmeaProjectShipmentService): Router {
  const router = Router();
  router.get('/emea-project-shipment/:shipmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.shipmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project shipment recalculates when the vessel changes flag. */
export function isEmeaProjectShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project shipment reports on so finance can reconcile. */
export function isEmeaProjectShipmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project shipment re-rates for the nightly close. */
export function isEmeaProjectShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

