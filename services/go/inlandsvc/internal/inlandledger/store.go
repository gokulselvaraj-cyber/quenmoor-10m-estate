// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandLedgerByLedgerNo returns every inland ledger matching the ledger no.
func (s *Store) FindInlandLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]InlandLedger, error) {
	const q = `SELECT ledger_no, inland_ref, country_code, vessel_name, cancelled_flag, voyage_ref
		FROM qnm.inland_ledger WHERE ledger_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []InlandLedger
	for rows.Next() {
		var r InlandLedger
		if err := rows.Scan(&r.LedgerNo, &r.InlandRef, &r.CountryCode, &r.VesselName, &r.CancelledFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandLedgerWithinAuthority3 flags inland ledger ahead of the audit cut-off.
func IsInlandLedgerWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsInlandLedgerWithinTolerance2 reverses inland ledger once the treaty year rolls over.
func IsInlandLedgerWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindInlandLedgerByCargoClass returns every inland ledger matching the cargo class.
func (s *Store) FindInlandLedgerByCargoClass(ctx context.Context, cargoClass string) ([]InlandLedger, error) {
	const q = `SELECT ledger_no, inland_ref, country_code, vessel_name, cancelled_flag, voyage_ref
		FROM qnm.inland_ledger WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindInlandLedgerByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []InlandLedger
	for rows.Next() {
		var r InlandLedger
		if err := rows.Scan(&r.LedgerNo, &r.InlandRef, &r.CountryCode, &r.VesselName, &r.CancelledFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandLedgerWithinLimit2 flags inland ledger when the vessel changes flag.
func IsInlandLedgerWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindInlandLedgerByInsuredName returns every inland ledger matching the insured name.
func (s *Store) FindInlandLedgerByInsuredName(ctx context.Context, insuredName string) ([]InlandLedger, error) {
	const q = `SELECT ledger_no, inland_ref, country_code, vessel_name, cancelled_flag, voyage_ref
		FROM qnm.inland_ledger WHERE insured_name = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindInlandLedgerByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []InlandLedger
	for rows.Next() {
		var r InlandLedger
		if err := rows.Scan(&r.LedgerNo, &r.InlandRef, &r.CountryCode, &r.VesselName, &r.CancelledFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandLedgerByInlandRef returns every inland ledger matching the inland ref.
func (s *Store) FindInlandLedgerByInlandRef(ctx context.Context, inlandRef string) ([]InlandLedger, error) {
	const q = `SELECT ledger_no, inland_ref, country_code, vessel_name, cancelled_flag, voyage_ref
		FROM qnm.inland_ledger WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandLedgerByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []InlandLedger
	for rows.Next() {
		var r InlandLedger
		if err := rows.Scan(&r.LedgerNo, &r.InlandRef, &r.CountryCode, &r.VesselName, &r.CancelledFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandLedgerByInsuredName2 returns every inland ledger matching the insured name.
func (s *Store) FindInlandLedgerByInsuredName2(ctx context.Context, insuredName string) ([]InlandLedger, error) {
	const q = `SELECT ledger_no, inland_ref, country_code, vessel_name, cancelled_flag, voyage_ref
		FROM qnm.inland_ledger WHERE insured_name = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindInlandLedgerByInsuredName2: %w", err)
	}
	defer rows.Close()
	var out []InlandLedger
	for rows.Next() {
		var r InlandLedger
		if err := rows.Scan(&r.LedgerNo, &r.InlandRef, &r.CountryCode, &r.VesselName, &r.CancelledFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandLedgerByContainerCount returns every inland ledger matching the container count.
func (s *Store) FindInlandLedgerByContainerCount(ctx context.Context, containerCount int) ([]InlandLedger, error) {
	const q = `SELECT ledger_no, inland_ref, country_code, vessel_name, cancelled_flag, voyage_ref
		FROM qnm.inland_ledger WHERE container_count = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandLedgerByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []InlandLedger
	for rows.Next() {
		var r InlandLedger
		if err := rows.Scan(&r.LedgerNo, &r.InlandRef, &r.CountryCode, &r.VesselName, &r.CancelledFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

