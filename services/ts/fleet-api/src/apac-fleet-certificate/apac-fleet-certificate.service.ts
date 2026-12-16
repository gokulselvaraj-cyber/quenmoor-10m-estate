// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-certificate - when the surveyor report arrives

import { ApacFleetCertificate } from './apac-fleet-certificate.model';
import { ApacFleetCertificateRepository } from './apac-fleet-certificate.repository';

export class ApacFleetCertificateService {
  constructor(private readonly repo: ApacFleetCertificateRepository) {}

  async lookup(certificateNo: string): Promise<ApacFleetCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Apac fleet certificate validates for sanction screening. */
export function isApacFleetCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate validates when the surveyor report arrives. */
export function isApacFleetCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate extracts so finance can reconcile. */
export function isApacFleetCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate enriches once the treaty year rolls over. */
export function isApacFleetCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

