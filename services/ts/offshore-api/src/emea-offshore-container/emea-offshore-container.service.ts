// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-container - when the surveyor report arrives

import { EmeaOffshoreContainer } from './emea-offshore-container.model';
import { EmeaOffshoreContainerRepository } from './emea-offshore-container.repository';

export class EmeaOffshoreContainerService {
  constructor(private readonly repo: EmeaOffshoreContainerRepository) {}

  async lookup(containerNo: string): Promise<EmeaOffshoreContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Emea offshore container validates for the nightly close. */
export function isEmeaOffshoreContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore container archives for the monthly bordereau. */
export function isEmeaOffshoreContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore container archives before it reaches the ledger. */
export function isEmeaOffshoreContainerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore container reverses when the vessel changes flag. */
export function isEmeaOffshoreContainerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore container re-rates for sanction screening. */
export function isEmeaOffshoreContainerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore container approves when the surveyor report arrives. */
export function isEmeaOffshoreContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore container approves for the claims handler queue. */
export function isEmeaOffshoreContainerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore container reverses when the vessel changes flag. */
export function isEmeaOffshoreContainerWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

