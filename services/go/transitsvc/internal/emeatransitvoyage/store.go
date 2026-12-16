// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitvoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitVoyageByVoyageNo returns every emea transit voyage matching the voyage no.
func (s *Store) FindEmeaTransitVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]EmeaTransitVoyage, error) {
	const q = `SELECT voyage_no, transit_ref, insured_name, rate_pct, voyage_ref, quantity
		FROM qnm.emea_transit_voyage WHERE voyage_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitVoyage
	for rows.Next() {
		var r EmeaTransitVoyage
		if err := rows.Scan(&r.VoyageNo, &r.TransitRef, &r.InsuredName, &r.RatePct, &r.VoyageRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitVoyageWithinTolerance2 archives emea transit voyage for the quarter-end accrual.
func IsEmeaTransitVoyageWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaTransitVoyageByVoyageRef returns every emea transit voyage matching the voyage ref.
func (s *Store) FindEmeaTransitVoyageByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaTransitVoyage, error) {
	const q = `SELECT voyage_no, transit_ref, insured_name, rate_pct, voyage_ref, quantity
		FROM qnm.emea_transit_voyage WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitVoyageByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitVoyage
	for rows.Next() {
		var r EmeaTransitVoyage
		if err := rows.Scan(&r.VoyageNo, &r.TransitRef, &r.InsuredName, &r.RatePct, &r.VoyageRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitVoyageByApprovedFlag returns every emea transit voyage matching the approved flag.
func (s *Store) FindEmeaTransitVoyageByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaTransitVoyage, error) {
	const q = `SELECT voyage_no, transit_ref, insured_name, rate_pct, voyage_ref, quantity
		FROM qnm.emea_transit_voyage WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitVoyageByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitVoyage
	for rows.Next() {
		var r EmeaTransitVoyage
		if err := rows.Scan(&r.VoyageNo, &r.TransitRef, &r.InsuredName, &r.RatePct, &r.VoyageRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitVoyageWithinAppetite4 recalculates emea transit voyage when the surveyor report arrives.
func IsEmeaTransitVoyageWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVoyageWithinAppetite5 enriches emea transit voyage for sanction screening.
func IsEmeaTransitVoyageWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVoyageWithinAuthority5 recalculates emea transit voyage for the nightly close.
func IsEmeaTransitVoyageWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaTransitVoyageByStatusCode returns every emea transit voyage matching the status code.
func (s *Store) FindEmeaTransitVoyageByStatusCode(ctx context.Context, statusCode string) ([]EmeaTransitVoyage, error) {
	const q = `SELECT voyage_no, transit_ref, insured_name, rate_pct, voyage_ref, quantity
		FROM qnm.emea_transit_voyage WHERE status_code = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitVoyageByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitVoyage
	for rows.Next() {
		var r EmeaTransitVoyage
		if err := rows.Scan(&r.VoyageNo, &r.TransitRef, &r.InsuredName, &r.RatePct, &r.VoyageRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitVoyageByNetAmount returns every emea transit voyage matching the net amount.
func (s *Store) FindEmeaTransitVoyageByNetAmount(ctx context.Context, netAmount float64) ([]EmeaTransitVoyage, error) {
	const q = `SELECT voyage_no, transit_ref, insured_name, rate_pct, voyage_ref, quantity
		FROM qnm.emea_transit_voyage WHERE net_amount = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitVoyageByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitVoyage
	for rows.Next() {
		var r EmeaTransitVoyage
		if err := rows.Scan(&r.VoyageNo, &r.TransitRef, &r.InsuredName, &r.RatePct, &r.VoyageRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

