// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-shipment - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaOffshoreShipmentService } from './emea-offshore-shipment.service';

export function emeaOffshoreShipmentRouter(service: EmeaOffshoreShipmentService): Router {
  const router = Router();
  router.get('/emea-offshore-shipment/:shipmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.shipmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore shipment archives after the broker amends the slip. */
export function isEmeaOffshoreShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment enriches for sanction screening. */
export function isEmeaOffshoreShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment allocates for the nightly close. */
export function isEmeaOffshoreShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore shipment loads before it reaches the ledger. */
export function isEmeaOffshoreShipmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

