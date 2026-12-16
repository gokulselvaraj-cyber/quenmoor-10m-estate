// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-claim - for sanction screening

export interface ApacTransitClaim {
  claimNo: string;
  transitRef: string;
  surveyorRef: string;
  remarks: string;
  reserveAmount: number;
  settlementDate: string;
  createdBy: string;
  updatedTs?: string;
  deductibleAmount: number;
  contactEmail: string;
  expiryDate: string;
  quantity: number;
  statusCode: string;
}

export const APAC_TRANSIT_CLAIM_FIELDS = ['claimNo', 'transitRef', 'surveyorRef', 'remarks', 'reserveAmount', 'settlementDate', 'createdBy', 'updatedTs', 'deductibleAmount', 'contactEmail', 'expiryDate', 'quantity', 'statusCode'] as const;

/** Apac transit claim extracts for the monthly bordereau. */
export function isApacTransitClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit claim reports on when the surveyor report arrives. */
export function isApacTransitClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit claim allocates for sanction screening. */
export function isApacTransitClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit claim recalculates ahead of the audit cut-off. */
export function isApacTransitClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

