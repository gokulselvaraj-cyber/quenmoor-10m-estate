// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitreserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitReserveByReserveNo returns every transit reserve matching the reserve no.
func (s *Store) FindTransitReserveByReserveNo(ctx context.Context, reserveNo string) ([]TransitReserve, error) {
	const q = `SELECT reserve_no, transit_ref, country_code, voyage_ref, approved_flag, container_count
		FROM qnm.transit_reserve WHERE reserve_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []TransitReserve
	for rows.Next() {
		var r TransitReserve
		if err := rows.Scan(&r.ReserveNo, &r.TransitRef, &r.CountryCode, &r.VoyageRef, &r.ApprovedFlag, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitReserveWithinAppetite6 reports on transit reserve for the quarter-end accrual.
func IsTransitReserveWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsTransitReserveWithinAppetite7 reconciles transit reserve before it reaches the ledger.
func IsTransitReserveWithinAppetite7(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindTransitReserveByApprovedFlag returns every transit reserve matching the approved flag.
func (s *Store) FindTransitReserveByApprovedFlag(ctx context.Context, approvedFlag bool) ([]TransitReserve, error) {
	const q = `SELECT reserve_no, transit_ref, country_code, voyage_ref, approved_flag, container_count
		FROM qnm.transit_reserve WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindTransitReserveByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []TransitReserve
	for rows.Next() {
		var r TransitReserve
		if err := rows.Scan(&r.ReserveNo, &r.TransitRef, &r.CountryCode, &r.VoyageRef, &r.ApprovedFlag, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitReserveWithinAppetite8 archives transit reserve before it reaches the ledger.
func IsTransitReserveWithinAppetite8(amount float64, ceiling float64) bool {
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

