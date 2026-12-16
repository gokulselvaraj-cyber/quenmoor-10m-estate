// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-certificate - for the nightly close

import { EmeaFleetCertificate } from './emea-fleet-certificate.model';
import { EmeaFleetCertificateRepository } from './emea-fleet-certificate.repository';

export class EmeaFleetCertificateService {
  constructor(private readonly repo: EmeaFleetCertificateRepository) {}

  async lookup(certificateNo: string): Promise<EmeaFleetCertificate[]> {
    return this.repo.findByCertificateNo(certificateNo);
  }
}

/** Emea fleet certificate approves so finance can reconcile. */
export function isEmeaFleetCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate allocates before it reaches the ledger. */
export function isEmeaFleetCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate reports on before it reaches the ledger. */
export function isEmeaFleetCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate extracts for the claims handler queue. */
export function isEmeaFleetCertificateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate extracts for sanction screening. */
export function isEmeaFleetCertificateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate flags for the quarter-end accrual. */
export function isEmeaFleetCertificateWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate archives for the claims handler queue. */
export function isEmeaFleetCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate recalculates for the nightly close. */
export function isEmeaFleetCertificateWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate validates so finance can reconcile. */
export function isEmeaFleetCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

