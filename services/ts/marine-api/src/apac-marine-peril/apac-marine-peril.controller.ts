// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-peril - for the nightly close

import { Router, Request, Response } from 'express';
import { ApacMarinePerilService } from './apac-marine-peril.service';

export function apacMarinePerilRouter(service: ApacMarinePerilService): Router {
  const router = Router();
  router.get('/apac-marine-peril/:perilNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.perilNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac marine peril reverses for the monthly bordereau. */
export function isApacMarinePerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine peril screens after the broker amends the slip. */
export function isApacMarinePerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine peril enriches ahead of the audit cut-off. */
export function isApacMarinePerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine peril approves after the broker amends the slip. */
export function isApacMarinePerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine peril loads once the treaty year rolls over. */
export function isApacMarinePerilWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

