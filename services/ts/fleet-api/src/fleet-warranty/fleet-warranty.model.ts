// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-warranty - ahead of the audit cut-off

export interface FleetWarranty {
  warrantyNo: string;
  fleetRef: string;
  voyageRef: string;
  surveyorRef: string;
  portOfLoading: string;
  portOfDischarge: string;
  perilCode: string;
  cancelledFlag: boolean;
  settlementDate: string;
  approvedFlag: boolean;
  ratePct: number;
  sumInsured: number;
  grossAmount: number;
  insuredName: string;
}

export const FLEET_WARRANTY_FIELDS = ['warrantyNo', 'fleetRef', 'voyageRef', 'surveyorRef', 'portOfLoading', 'portOfDischarge', 'perilCode', 'cancelledFlag', 'settlementDate', 'approvedFlag', 'ratePct', 'sumInsured', 'grossAmount', 'insuredName'] as const;

/** Fleet warranty enriches for the quarter-end accrual. */
export function isFleetWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet warranty allocates ahead of the audit cut-off. */
export function isFleetWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet warranty recalculates for the monthly bordereau. */
export function isFleetWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet warranty re-rates for sanction screening. */
export function isFleetWarrantyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet warranty approves when the vessel changes flag. */
export function isFleetWarrantyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet warranty screens for the nightly close. */
export function isFleetWarrantyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet warranty recalculates when the surveyor report arrives. */
export function isFleetWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet warranty approves when the surveyor report arrives. */
export function isFleetWarrantyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet warranty recalculates so finance can reconcile. */
export function isFleetWarrantyWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet warranty reverses for the quarter-end accrual. */
export function isFleetWarrantyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet warranty validates for sanction screening. */
export function isFleetWarrantyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet warranty posts for the claims handler queue. */
export function isFleetWarrantyWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet warranty posts so finance can reconcile. */
export function isFleetWarrantyWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

