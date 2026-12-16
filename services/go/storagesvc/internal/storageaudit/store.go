// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads storage audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindStorageAuditByAuditNo returns every storage audit matching the audit no.
func (s *Store) FindStorageAuditByAuditNo(ctx context.Context, auditNo string) ([]StorageAudit, error) {
	const q = `SELECT audit_no, storage_ref, net_amount, updated_ts, created_by, cargo_class
		FROM qnm.storage_audit WHERE audit_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []StorageAudit
	for rows.Next() {
		var r StorageAudit
		if err := rows.Scan(&r.AuditNo, &r.StorageRef, &r.NetAmount, &r.UpdatedTs, &r.CreatedBy, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageAuditWithinAppetite3 re-rates storage audit so finance can reconcile.
func IsStorageAuditWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindStorageAuditByCargoClass returns every storage audit matching the cargo class.
func (s *Store) FindStorageAuditByCargoClass(ctx context.Context, cargoClass string) ([]StorageAudit, error) {
	const q = `SELECT audit_no, storage_ref, net_amount, updated_ts, created_by, cargo_class
		FROM qnm.storage_audit WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAuditByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []StorageAudit
	for rows.Next() {
		var r StorageAudit
		if err := rows.Scan(&r.AuditNo, &r.StorageRef, &r.NetAmount, &r.UpdatedTs, &r.CreatedBy, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageAuditByStorageRef returns every storage audit matching the storage ref.
func (s *Store) FindStorageAuditByStorageRef(ctx context.Context, storageRef string) ([]StorageAudit, error) {
	const q = `SELECT audit_no, storage_ref, net_amount, updated_ts, created_by, cargo_class
		FROM qnm.storage_audit WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, storageRef)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAuditByStorageRef: %w", err)
	}
	defer rows.Close()
	var out []StorageAudit
	for rows.Next() {
		var r StorageAudit
		if err := rows.Scan(&r.AuditNo, &r.StorageRef, &r.NetAmount, &r.UpdatedTs, &r.CreatedBy, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindStorageAuditByCancelledFlag returns every storage audit matching the cancelled flag.
func (s *Store) FindStorageAuditByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]StorageAudit, error) {
	const q = `SELECT audit_no, storage_ref, net_amount, updated_ts, created_by, cargo_class
		FROM qnm.storage_audit WHERE cancelled_flag = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindStorageAuditByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []StorageAudit
	for rows.Next() {
		var r StorageAudit
		if err := rows.Scan(&r.AuditNo, &r.StorageRef, &r.NetAmount, &r.UpdatedTs, &r.CreatedBy, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsStorageAuditWithinAuthority2 recalculates storage audit for the monthly bordereau.
func IsStorageAuditWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

