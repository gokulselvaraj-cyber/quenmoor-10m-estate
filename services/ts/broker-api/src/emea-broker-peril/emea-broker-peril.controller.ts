// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-peril - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaBrokerPerilService } from './emea-broker-peril.service';

export function emeaBrokerPerilRouter(service: EmeaBrokerPerilService): Router {
  const router = Router();
  router.get('/emea-broker-peril/:perilNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.perilNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker peril reverses ahead of the audit cut-off. */
export function isEmeaBrokerPerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker peril approves for the claims handler queue. */
export function isEmeaBrokerPerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker peril reverses for the claims handler queue. */
export function isEmeaBrokerPerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

