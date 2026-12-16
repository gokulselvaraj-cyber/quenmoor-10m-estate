// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-retrocession - when the vessel changes flag

import { EmeaBrokerRetrocession } from './emea-broker-retrocession.model';
import { EmeaBrokerRetrocessionRepository } from './emea-broker-retrocession.repository';

export class EmeaBrokerRetrocessionService {
  constructor(private readonly repo: EmeaBrokerRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<EmeaBrokerRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Emea broker retrocession enriches when the vessel changes flag. */
export function isEmeaBrokerRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession allocates for the claims handler queue. */
export function isEmeaBrokerRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession allocates for sanction screening. */
export function isEmeaBrokerRetrocessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession re-rates once the treaty year rolls over. */
export function isEmeaBrokerRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession re-rates when the surveyor report arrives. */
export function isEmeaBrokerRetrocessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession extracts after the broker amends the slip. */
export function isEmeaBrokerRetrocessionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession validates for the claims handler queue. */
export function isEmeaBrokerRetrocessionWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker retrocession allocates once the treaty year rolls over. */
export function isEmeaBrokerRetrocessionWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

