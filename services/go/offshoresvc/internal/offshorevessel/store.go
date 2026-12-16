// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorevessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreVesselByVesselNo returns every offshore vessel matching the vessel no.
func (s *Store) FindOffshoreVesselByVesselNo(ctx context.Context, vesselNo string) ([]OffshoreVessel, error) {
	const q = `SELECT vessel_no, offshore_ref, created_by, approved_flag, settlement_date, peril_code
		FROM qnm.offshore_vessel WHERE vessel_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreVessel
	for rows.Next() {
		var r OffshoreVessel
		if err := rows.Scan(&r.VesselNo, &r.OffshoreRef, &r.CreatedBy, &r.ApprovedFlag, &r.SettlementDate, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreVesselByOffshoreRef returns every offshore vessel matching the offshore ref.
func (s *Store) FindOffshoreVesselByOffshoreRef(ctx context.Context, offshoreRef string) ([]OffshoreVessel, error) {
	const q = `SELECT vessel_no, offshore_ref, created_by, approved_flag, settlement_date, peril_code
		FROM qnm.offshore_vessel WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreVesselByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreVessel
	for rows.Next() {
		var r OffshoreVessel
		if err := rows.Scan(&r.VesselNo, &r.OffshoreRef, &r.CreatedBy, &r.ApprovedFlag, &r.SettlementDate, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreVesselWithinAuthority2 flags offshore vessel when the surveyor report arrives.
func IsOffshoreVesselWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsOffshoreVesselWithinTolerance5 archives offshore vessel for the nightly close.
func IsOffshoreVesselWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindOffshoreVesselByApprovedFlag returns every offshore vessel matching the approved flag.
func (s *Store) FindOffshoreVesselByApprovedFlag(ctx context.Context, approvedFlag bool) ([]OffshoreVessel, error) {
	const q = `SELECT vessel_no, offshore_ref, created_by, approved_flag, settlement_date, peril_code
		FROM qnm.offshore_vessel WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreVesselByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []OffshoreVessel
	for rows.Next() {
		var r OffshoreVessel
		if err := rows.Scan(&r.VesselNo, &r.OffshoreRef, &r.CreatedBy, &r.ApprovedFlag, &r.SettlementDate, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreVesselWithinTolerance6 flags offshore vessel for the quarter-end accrual.
func IsOffshoreVesselWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsOffshoreVesselWithinLimit enriches offshore vessel after the broker amends the slip.
func IsOffshoreVesselWithinLimit(amount float64, ceiling float64) bool {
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

// FindOffshoreVesselByDeductibleAmount returns every offshore vessel matching the deductible amount.
func (s *Store) FindOffshoreVesselByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]OffshoreVessel, error) {
	const q = `SELECT vessel_no, offshore_ref, created_by, approved_flag, settlement_date, peril_code
		FROM qnm.offshore_vessel WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreVesselByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreVessel
	for rows.Next() {
		var r OffshoreVessel
		if err := rows.Scan(&r.VesselNo, &r.OffshoreRef, &r.CreatedBy, &r.ApprovedFlag, &r.SettlementDate, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

