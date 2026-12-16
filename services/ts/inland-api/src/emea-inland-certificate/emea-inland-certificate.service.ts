// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-certificate - before it reaches the ledger

import { EmeaInlandCertificate } from './emea-inland-certificate.model';
import { EmeaInlandCertificateRepository } from './emea-inland-certificate.repository';

export class EmeaInlandCertificateService {
  constructor(private readonly repo: EmeaInlandCertificateRepository) {}

  async lookup(certificateNo: string): Promise<EmeaInlandCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Emea inland certificate recalculates when the surveyor report arrives. */
export function isEmeaInlandCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland certificate approves for the quarter-end accrual. */
export function isEmeaInlandCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland certificate reports on so finance can reconcile. */
export function isEmeaInlandCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland certificate recalculates when the surveyor report arrives. */
export function isEmeaInlandCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland certificate reports on for the monthly bordereau. */
export function isEmeaInlandCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland certificate re-rates for the claims handler queue. */
export function isEmeaInlandCertificateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland certificate reconciles so finance can reconcile. */
export function isEmeaInlandCertificateWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland certificate reconciles for sanction screening. */
export function isEmeaInlandCertificateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland certificate validates ahead of the audit cut-off. */
export function isEmeaInlandCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland certificate archives when the vessel changes flag. */
export function isEmeaInlandCertificateWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

