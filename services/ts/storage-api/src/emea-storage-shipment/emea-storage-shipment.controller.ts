// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-shipment - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaStorageShipmentService } from './emea-storage-shipment.service';

export function emeaStorageShipmentRouter(service: EmeaStorageShipmentService): Router {
  const router = Router();
  router.get('/emea-storage-shipment/:shipmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.shipmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage shipment reports on after the broker amends the slip. */
export function isEmeaStorageShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage shipment reports on before it reaches the ledger. */
export function isEmeaStorageShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage shipment posts so finance can reconcile. */
export function isEmeaStorageShipmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage shipment archives for the nightly close. */
export function isEmeaStorageShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

