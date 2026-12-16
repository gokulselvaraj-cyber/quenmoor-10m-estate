// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-warranty - for the claims handler queue

import { ApacMarineWarranty } from './apac-marine-warranty.model';
import { ApacMarineWarrantyRepository } from './apac-marine-warranty.repository';

export class ApacMarineWarrantyService {
  constructor(private readonly repo: ApacMarineWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<ApacMarineWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Apac marine warranty approves when the surveyor report arrives. */
export function isApacMarineWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine warranty posts so finance can reconcile. */
export function isApacMarineWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine warranty validates when the surveyor report arrives. */
export function isApacMarineWarrantyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine warranty loads for the monthly bordereau. */
export function isApacMarineWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine warranty validates ahead of the audit cut-off. */
export function isApacMarineWarrantyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

