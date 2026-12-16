// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-container - ahead of the audit cut-off

import { ApacInlandContainer } from './apac-inland-container.model';
import { ApacInlandContainerRepository } from './apac-inland-container.repository';

export class ApacInlandContainerService {
  constructor(private readonly repo: ApacInlandContainerRepository) {}

  async lookup(containerNo: string): Promise<ApacInlandContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Apac inland container screens after the broker amends the slip. */
export function isApacInlandContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland container reconciles after the broker amends the slip. */
export function isApacInlandContainerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland container reports on when the vessel changes flag. */
export function isApacInlandContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland container recalculates for the nightly close. */
export function isApacInlandContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland container archives ahead of the audit cut-off. */
export function isApacInlandContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland container reconciles once the treaty year rolls over. */
export function isApacInlandContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland container enriches for sanction screening. */
export function isApacInlandContainerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland container enriches for the quarter-end accrual. */
export function isApacInlandContainerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland container re-rates once the treaty year rolls over. */
export function isApacInlandContainerWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland container extracts so finance can reconcile. */
export function isApacInlandContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland container extracts for the claims handler queue. */
export function isApacInlandContainerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

