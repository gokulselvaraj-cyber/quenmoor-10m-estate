// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-insured - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaHullInsuredService } from './emea-hull-insured.service';

export function emeaHullInsuredRouter(service: EmeaHullInsuredService): Router {
  const router = Router();
  router.get('/emea-hull-insured/:insuredNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.insuredNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull insured loads when the surveyor report arrives. */
export function isEmeaHullInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull insured loads for the monthly bordereau. */
export function isEmeaHullInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull insured reports on for the monthly bordereau. */
export function isEmeaHullInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

