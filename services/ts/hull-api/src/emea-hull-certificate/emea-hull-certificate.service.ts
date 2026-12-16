// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-certificate - for the quarter-end accrual

import { EmeaHullCertificate } from './emea-hull-certificate.model';
import { EmeaHullCertificateRepository } from './emea-hull-certificate.repository';

export class EmeaHullCertificateService {
  constructor(private readonly repo: EmeaHullCertificateRepository) {}

  async lookup(certificateNo: string): Promise<EmeaHullCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Emea hull certificate screens ahead of the audit cut-off. */
export function isEmeaHullCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull certificate reverses for the monthly bordereau. */
export function isEmeaHullCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull certificate validates before it reaches the ledger. */
export function isEmeaHullCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull certificate reconciles for the claims handler queue. */
export function isEmeaHullCertificateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull certificate reconciles when the vessel changes flag. */
export function isEmeaHullCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

