// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-certificate - before it reaches the ledger

export interface EmeaFleetCertificate {
  certificateNo: string;
  fleetRef: string;
  containerCount: number;
  insuredName: string;
  statusCode: string;
  cancelledFlag: boolean;
  ratePct: number;
  portOfDischarge: string;
  approvedFlag: boolean;
  netAmount: number;
  createdTs?: string;
  vesselName: string;
}

export const EMEA_FLEET_CERTIFICATE_FIELDS = ['certificateNo', 'fleetRef', 'containerCount', 'insuredName', 'statusCode', 'cancelledFlag', 'ratePct', 'portOfDischarge', 'approvedFlag', 'netAmount', 'createdTs', 'vesselName'] as const;

/** Emea fleet certificate posts for the nightly close. */
export function isEmeaFleetCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate allocates for the nightly close. */
export function isEmeaFleetCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate posts for the nightly close. */
export function isEmeaFleetCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate reconciles for the claims handler queue. */
export function isEmeaFleetCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

