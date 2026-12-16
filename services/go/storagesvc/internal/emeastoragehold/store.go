// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragehold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageHoldByHoldNo returns every emea storage hold matching the hold no.
func (s *Store) FindEmeaStorageHoldByHoldNo(ctx context.Context, holdNo string) ([]EmeaStorageHold, error) {
	const q = `SELECT hold_no, storage_ref, peril_code, port_of_discharge, rate_pct, cancelled_flag
		FROM qnm.emea_storage_hold WHERE hold_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageHold
	for rows.Next() {
		var r EmeaStorageHold
		if err := rows.Scan(&r.HoldNo, &r.StorageRef, &r.PerilCode, &r.PortOfDischarge, &r.RatePct, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageHoldByRemarks returns every emea storage hold matching the remarks.
func (s *Store) FindEmeaStorageHoldByRemarks(ctx context.Context, remarks string) ([]EmeaStorageHold, error) {
	const q = `SELECT hold_no, storage_ref, peril_code, port_of_discharge, rate_pct, cancelled_flag
		FROM qnm.emea_storage_hold WHERE remarks = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageHoldByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageHold
	for rows.Next() {
		var r EmeaStorageHold
		if err := rows.Scan(&r.HoldNo, &r.StorageRef, &r.PerilCode, &r.PortOfDischarge, &r.RatePct, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageHoldWithinAuthority posts emea storage hold before it reaches the ledger.
func IsEmeaStorageHoldWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaStorageHoldByContactEmail returns every emea storage hold matching the contact email.
func (s *Store) FindEmeaStorageHoldByContactEmail(ctx context.Context, contactEmail string) ([]EmeaStorageHold, error) {
	const q = `SELECT hold_no, storage_ref, peril_code, port_of_discharge, rate_pct, cancelled_flag
		FROM qnm.emea_storage_hold WHERE contact_email = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageHoldByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageHold
	for rows.Next() {
		var r EmeaStorageHold
		if err := rows.Scan(&r.HoldNo, &r.StorageRef, &r.PerilCode, &r.PortOfDischarge, &r.RatePct, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageHoldWithinAuthority2 loads emea storage hold for the claims handler queue.
func IsEmeaStorageHoldWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaStorageHoldWithinAppetite2 extracts emea storage hold for the claims handler queue.
func IsEmeaStorageHoldWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaStorageHoldWithinAppetite3 approves emea storage hold for sanction screening.
func IsEmeaStorageHoldWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaStorageHoldByLineCount returns every emea storage hold matching the line count.
func (s *Store) FindEmeaStorageHoldByLineCount(ctx context.Context, lineCount int) ([]EmeaStorageHold, error) {
	const q = `SELECT hold_no, storage_ref, peril_code, port_of_discharge, rate_pct, cancelled_flag
		FROM qnm.emea_storage_hold WHERE line_count = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageHoldByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageHold
	for rows.Next() {
		var r EmeaStorageHold
		if err := rows.Scan(&r.HoldNo, &r.StorageRef, &r.PerilCode, &r.PortOfDischarge, &r.RatePct, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageHoldWithinAuthority3 recalculates emea storage hold for the quarter-end accrual.
func IsEmeaStorageHoldWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaStorageHoldWithinTolerance3 reconciles emea storage hold ahead of the audit cut-off.
func IsEmeaStorageHoldWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

