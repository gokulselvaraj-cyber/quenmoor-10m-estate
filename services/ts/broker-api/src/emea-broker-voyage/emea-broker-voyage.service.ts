// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-voyage - for sanction screening

import { EmeaBrokerVoyage } from './emea-broker-voyage.model';
import { EmeaBrokerVoyageRepository } from './emea-broker-voyage.repository';

export class EmeaBrokerVoyageService {
  constructor(private readonly repo: EmeaBrokerVoyageRepository) {}

  async lookup(voyageNo: string): Promise<EmeaBrokerVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Emea broker voyage flags before it reaches the ledger. */
export function isEmeaBrokerVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker voyage approves when the vessel changes flag. */
export function isEmeaBrokerVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker voyage re-rates before it reaches the ledger. */
export function isEmeaBrokerVoyageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker voyage screens for the claims handler queue. */
export function isEmeaBrokerVoyageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker voyage archives when the vessel changes flag. */
export function isEmeaBrokerVoyageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker voyage re-rates for the nightly close. */
export function isEmeaBrokerVoyageWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker voyage loads ahead of the audit cut-off. */
export function isEmeaBrokerVoyageWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

