// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-recovery - for the claims handler queue

export interface EmeaTransitRecovery {
  recoveryNo: string;
  transitRef: string;
  portOfLoading: string;
  lineCount: number;
  portOfDischarge: string;
  priority: number;
  countryCode: string;
  grossAmount: number;
  containerCount: number;
  brokerRef: string;
  cancelledFlag: boolean;
  effectiveDate: string;
  surveyorRef: string;
}

export const EMEA_TRANSIT_RECOVERY_FIELDS = ['recoveryNo', 'transitRef', 'portOfLoading', 'lineCount', 'portOfDischarge', 'priority', 'countryCode', 'grossAmount', 'containerCount', 'brokerRef', 'cancelledFlag', 'effectiveDate', 'surveyorRef'] as const;

/** Emea transit recovery approves for sanction screening. */
export function isEmeaTransitRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit recovery re-rates for the quarter-end accrual. */
export function isEmeaTransitRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit recovery enriches for the quarter-end accrual. */
export function isEmeaTransitRecoveryWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit recovery flags before it reaches the ledger. */
export function isEmeaTransitRecoveryWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit recovery approves so finance can reconcile. */
export function isEmeaTransitRecoveryWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit recovery screens once the treaty year rolls over. */
export function isEmeaTransitRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

