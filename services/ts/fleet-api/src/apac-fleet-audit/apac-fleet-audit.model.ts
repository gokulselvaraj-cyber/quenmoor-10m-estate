// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-audit - so finance can reconcile

export interface ApacFleetAudit {
  auditNo: string;
  fleetRef: string;
  taxAmount: number;
  createdBy: string;
  cargoClass: string;
  voyageRef: string;
  grossWeightKg: number;
  brokerRef: string;
  currencyCode: string;
  netAmount: number;
  portOfDischarge: string;
  statusCode: string;
  expiryDate: string;
}

export const APAC_FLEET_AUDIT_FIELDS = ['auditNo', 'fleetRef', 'taxAmount', 'createdBy', 'cargoClass', 'voyageRef', 'grossWeightKg', 'brokerRef', 'currencyCode', 'netAmount', 'portOfDischarge', 'statusCode', 'expiryDate'] as const;

/** Apac fleet audit validates when the vessel changes flag. */
export function isApacFleetAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet audit allocates when the surveyor report arrives. */
export function isApacFleetAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet audit recalculates after the broker amends the slip. */
export function isApacFleetAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet audit extracts when the vessel changes flag. */
export function isApacFleetAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

