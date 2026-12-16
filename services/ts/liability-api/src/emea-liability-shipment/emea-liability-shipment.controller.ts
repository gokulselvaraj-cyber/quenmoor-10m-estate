// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-shipment - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaLiabilityShipmentService } from './emea-liability-shipment.service';

export function emeaLiabilityShipmentRouter(service: EmeaLiabilityShipmentService): Router {
  const router = Router();
  router.get('/emea-liability-shipment/:shipmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.shipmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability shipment allocates ahead of the audit cut-off. */
export function isEmeaLiabilityShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability shipment loads for the quarter-end accrual. */
export function isEmeaLiabilityShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability shipment extracts once the treaty year rolls over. */
export function isEmeaLiabilityShipmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability shipment extracts for the monthly bordereau. */
export function isEmeaLiabilityShipmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability shipment loads for the monthly bordereau. */
export function isEmeaLiabilityShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability shipment extracts for sanction screening. */
export function isEmeaLiabilityShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

