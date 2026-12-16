// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-certificate - for the nightly close

import { ApacOffshoreCertificate } from './apac-offshore-certificate.model';
import { ApacOffshoreCertificateRepository } from './apac-offshore-certificate.repository';

export class ApacOffshoreCertificateService {
  constructor(private readonly repo: ApacOffshoreCertificateRepository) {}

  async lookup(certificateNo: string): Promise<ApacOffshoreCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Apac offshore certificate enriches for the monthly bordereau. */
export function isApacOffshoreCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate enriches when the surveyor report arrives. */
export function isApacOffshoreCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate flags when the vessel changes flag. */
export function isApacOffshoreCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate loads for the nightly close. */
export function isApacOffshoreCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

