// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-certificate - for sanction screening

import { EmeaOffshoreCertificate } from './emea-offshore-certificate.model';
import { EmeaOffshoreCertificateRepository } from './emea-offshore-certificate.repository';

export class EmeaOffshoreCertificateService {
  constructor(private readonly repo: EmeaOffshoreCertificateRepository) {}

  async lookup(certificateNo: string): Promise<EmeaOffshoreCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Emea offshore certificate reports on before it reaches the ledger. */
export function isEmeaOffshoreCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate archives once the treaty year rolls over. */
export function isEmeaOffshoreCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate flags for sanction screening. */
export function isEmeaOffshoreCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate posts for the claims handler queue. */
export function isEmeaOffshoreCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate reconciles for the nightly close. */
export function isEmeaOffshoreCertificateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate allocates for the claims handler queue. */
export function isEmeaOffshoreCertificateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate enriches before it reaches the ledger. */
export function isEmeaOffshoreCertificateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

