// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-carrier - after the broker amends the slip

import { ApacBrokerCarrier } from './apac-broker-carrier.model';
import { ApacBrokerCarrierRepository } from './apac-broker-carrier.repository';

export class ApacBrokerCarrierService {
  constructor(private readonly repo: ApacBrokerCarrierRepository) {}

  async lookup(carrierNo: string): Promise<ApacBrokerCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Apac broker carrier enriches so finance can reconcile. */
export function isApacBrokerCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker carrier allocates for the claims handler queue. */
export function isApacBrokerCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker carrier allocates once the treaty year rolls over. */
export function isApacBrokerCarrierWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker carrier re-rates for the nightly close. */
export function isApacBrokerCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker carrier recalculates when the vessel changes flag. */
export function isApacBrokerCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker carrier allocates for the claims handler queue. */
export function isApacBrokerCarrierWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker carrier reverses so finance can reconcile. */
export function isApacBrokerCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker carrier archives when the surveyor report arrives. */
export function isApacBrokerCarrierWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

