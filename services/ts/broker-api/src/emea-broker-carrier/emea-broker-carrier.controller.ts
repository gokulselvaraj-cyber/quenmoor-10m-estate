// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-carrier - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaBrokerCarrierService } from './emea-broker-carrier.service';

export function emeaBrokerCarrierRouter(service: EmeaBrokerCarrierService): Router {
  const router = Router();
  router.get('/emea-broker-carrier/:carrierNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.carrierNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker carrier loads once the treaty year rolls over. */
export function isEmeaBrokerCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker carrier recalculates ahead of the audit cut-off. */
export function isEmeaBrokerCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker carrier recalculates for the claims handler queue. */
export function isEmeaBrokerCarrierWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker carrier recalculates so finance can reconcile. */
export function isEmeaBrokerCarrierWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker carrier archives for the claims handler queue. */
export function isEmeaBrokerCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

