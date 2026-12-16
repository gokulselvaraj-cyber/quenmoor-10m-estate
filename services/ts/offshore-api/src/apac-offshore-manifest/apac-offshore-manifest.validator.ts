// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-manifest - so finance can reconcile

import { ApacOffshoreManifest } from './apac-offshore-manifest.model';

function checkManifestNo(rec: Partial<ApacOffshoreManifest>, errors: string[]): void {
  const value = rec.manifestNo;
  if (value === undefined || value.trim() === '') {
    errors.push('manifest no is required');
  } else if (value.length > 12) {
    errors.push('manifest no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<ApacOffshoreManifest>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacOffshoreManifest>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkRemarks(rec: Partial<ApacOffshoreManifest>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacOffshoreManifest>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkPriority(rec: Partial<ApacOffshoreManifest>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkCreatedTs(rec: Partial<ApacOffshoreManifest>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkLineCount(rec: Partial<ApacOffshoreManifest>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkTreatyRef(rec: Partial<ApacOffshoreManifest>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkContainerCount(rec: Partial<ApacOffshoreManifest>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacOffshoreManifest>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateApacOffshoreManifest(rec: Partial<ApacOffshoreManifest>): string[] {
  const errors: string[] = [];
  checkManifestNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkRemarks(rec, errors);
  checkBrokerRef(rec, errors);
  checkPriority(rec, errors);
  checkCreatedTs(rec, errors);
  checkLineCount(rec, errors);
  checkTreatyRef(rec, errors);
  checkContainerCount(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

function checkApprovedFlag2(rec: Partial<ApacOffshoreManifest>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkManifestNo2(rec: Partial<ApacOffshoreManifest>, errors: string[]): void {
  const value = rec.manifestNo;
  if (value === undefined || value.trim() === '') {
    errors.push('manifest no is required');
  } else if (value.length > 12) {
    errors.push('manifest no must be at most 12 characters');
  }
}

