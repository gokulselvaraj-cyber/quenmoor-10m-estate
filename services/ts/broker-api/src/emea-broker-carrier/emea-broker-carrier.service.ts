// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-carrier - once the treaty year rolls over

import { EmeaBrokerCarrier } from './emea-broker-carrier.model';
import { EmeaBrokerCarrierRepository } from './emea-broker-carrier.repository';

export class EmeaBrokerCarrierService {
  constructor(private readonly repo: EmeaBrokerCarrierRepository) {}

  async lookup(carrierNo: string): Promise<EmeaBrokerCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Emea broker carrier posts for the monthly bordereau. */
export function isEmeaBrokerCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker carrier enriches ahead of the audit cut-off. */
export function isEmeaBrokerCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker carrier validates for sanction screening. */
export function isEmeaBrokerCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker carrier validates so finance can reconcile. */
export function isEmeaBrokerCarrierWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker carrier posts for the monthly bordereau. */
export function isEmeaBrokerCarrierWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

