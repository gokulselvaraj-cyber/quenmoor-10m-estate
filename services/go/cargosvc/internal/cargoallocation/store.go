// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoallocation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo allocation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoAllocationByAllocationNo returns every cargo allocation matching the allocation no.
func (s *Store) FindCargoAllocationByAllocationNo(ctx context.Context, allocationNo string) ([]CargoAllocation, error) {
	const q = `SELECT allocation_no, cargo_ref, vessel_name, tax_amount, lien_flag, approved_flag
		FROM qnm.cargo_allocation WHERE allocation_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoAllocationByAllocationNo: %w", err)
	}
	defer rows.Close()
	var out []CargoAllocation
	for rows.Next() {
		var r CargoAllocation
		if err := rows.Scan(&r.AllocationNo, &r.CargoRef, &r.VesselName, &r.TaxAmount, &r.LienFlag, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoAllocationByAllocationNo2 returns every cargo allocation matching the allocation no.
func (s *Store) FindCargoAllocationByAllocationNo2(ctx context.Context, allocationNo string) ([]CargoAllocation, error) {
	const q = `SELECT allocation_no, cargo_ref, vessel_name, tax_amount, lien_flag, approved_flag
		FROM qnm.cargo_allocation WHERE allocation_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, allocationNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoAllocationByAllocationNo2: %w", err)
	}
	defer rows.Close()
	var out []CargoAllocation
	for rows.Next() {
		var r CargoAllocation
		if err := rows.Scan(&r.AllocationNo, &r.CargoRef, &r.VesselName, &r.TaxAmount, &r.LienFlag, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoAllocationWithinAppetite6 reports on cargo allocation when the surveyor report arrives.
func IsCargoAllocationWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsCargoAllocationWithinAuthority3 enriches cargo allocation for the nightly close.
func IsCargoAllocationWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindCargoAllocationByPortOfDischarge returns every cargo allocation matching the port of discharge.
func (s *Store) FindCargoAllocationByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]CargoAllocation, error) {
	const q = `SELECT allocation_no, cargo_ref, vessel_name, tax_amount, lien_flag, approved_flag
		FROM qnm.cargo_allocation WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindCargoAllocationByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []CargoAllocation
	for rows.Next() {
		var r CargoAllocation
		if err := rows.Scan(&r.AllocationNo, &r.CargoRef, &r.VesselName, &r.TaxAmount, &r.LienFlag, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoAllocationByRemarks returns every cargo allocation matching the remarks.
func (s *Store) FindCargoAllocationByRemarks(ctx context.Context, remarks string) ([]CargoAllocation, error) {
	const q = `SELECT allocation_no, cargo_ref, vessel_name, tax_amount, lien_flag, approved_flag
		FROM qnm.cargo_allocation WHERE remarks = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindCargoAllocationByRemarks: %w", err)
	}
	defer rows.Close()
	var out []CargoAllocation
	for rows.Next() {
		var r CargoAllocation
		if err := rows.Scan(&r.AllocationNo, &r.CargoRef, &r.VesselName, &r.TaxAmount, &r.LienFlag, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

