// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-shipment - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaInlandShipmentService } from './emea-inland-shipment.service';

export function emeaInlandShipmentRouter(service: EmeaInlandShipmentService): Router {
  const router = Router();
  router.get('/emea-inland-shipment/:shipmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.shipmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland shipment archives when the surveyor report arrives. */
export function isEmeaInlandShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment re-rates for sanction screening. */
export function isEmeaInlandShipmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland shipment loads for sanction screening. */
export function isEmeaInlandShipmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland shipment reconciles when the surveyor report arrives. */
export function isEmeaInlandShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland shipment approves so finance can reconcile. */
export function isEmeaInlandShipmentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment reports on once the treaty year rolls over. */
export function isEmeaInlandShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland shipment allocates for sanction screening. */
export function isEmeaInlandShipmentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland shipment re-rates ahead of the audit cut-off. */
export function isEmeaInlandShipmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland shipment enriches when the vessel changes flag. */
export function isEmeaInlandShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment approves before it reaches the ledger. */
export function isEmeaInlandShipmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland shipment re-rates for the claims handler queue. */
export function isEmeaInlandShipmentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland shipment reconciles so finance can reconcile. */
export function isEmeaInlandShipmentWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

