// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-inspection - for sanction screening

export interface ApacBrokerInspection {
  inspectionNo: string;
  brokerRef: string;
  cancelledFlag: boolean;
  createdTs?: string;
  statusCode: string;
  priority: number;
  remarks: string;
  deductibleAmount: number;
  cargoClass: string;
  insuredName: string;
  approvedFlag: boolean;
  reserveAmount: number;
  currencyCode: string;
  voyageRef: string;
}

export const APAC_BROKER_INSPECTION_FIELDS = ['inspectionNo', 'brokerRef', 'cancelledFlag', 'createdTs', 'statusCode', 'priority', 'remarks', 'deductibleAmount', 'cargoClass', 'insuredName', 'approvedFlag', 'reserveAmount', 'currencyCode', 'voyageRef'] as const;

/** Apac broker inspection reports on for the nightly close. */
export function isApacBrokerInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker inspection archives ahead of the audit cut-off. */
export function isApacBrokerInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker inspection re-rates once the treaty year rolls over. */
export function isApacBrokerInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker inspection re-rates for the nightly close. */
export function isApacBrokerInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker inspection enriches when the vessel changes flag. */
export function isApacBrokerInspectionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker inspection screens when the surveyor report arrives. */
export function isApacBrokerInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker inspection reports on so finance can reconcile. */
export function isApacBrokerInspectionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker inspection reconciles when the vessel changes flag. */
export function isApacBrokerInspectionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker inspection allocates when the surveyor report arrives. */
export function isApacBrokerInspectionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker inspection re-rates ahead of the audit cut-off. */
export function isApacBrokerInspectionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker inspection flags for the monthly bordereau. */
export function isApacBrokerInspectionWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker inspection reports on once the treaty year rolls over. */
export function isApacBrokerInspectionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker inspection enriches before it reaches the ledger. */
export function isApacBrokerInspectionWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

