// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-certificate - when the surveyor report arrives

import { EmeaReinsuranceCertificate } from './emea-reinsurance-certificate.model';
import { EmeaReinsuranceCertificateRepository } from './emea-reinsurance-certificate.repository';

export class EmeaReinsuranceCertificateService {
  constructor(private readonly repo: EmeaReinsuranceCertificateRepository) {}

  async lookup(certificateNo: string): Promise<EmeaReinsuranceCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Emea reinsurance certificate enriches for the claims handler queue. */
export function isEmeaReinsuranceCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance certificate enriches for the monthly bordereau. */
export function isEmeaReinsuranceCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance certificate reconciles before it reaches the ledger. */
export function isEmeaReinsuranceCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance certificate flags for the claims handler queue. */
export function isEmeaReinsuranceCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance certificate archives when the surveyor report arrives. */
export function isEmeaReinsuranceCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

