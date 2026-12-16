// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads transit peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitPerilByPerilNo returns every transit peril matching the peril no.
func (s *Store) FindTransitPerilByPerilNo(ctx context.Context, perilNo string) ([]TransitPeril, error) {
	const q = `SELECT peril_no, transit_ref, created_by, port_of_loading, peril_code, approved_flag
		FROM qnm.transit_peril WHERE peril_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []TransitPeril
	for rows.Next() {
		var r TransitPeril
		if err := rows.Scan(&r.PerilNo, &r.TransitRef, &r.CreatedBy, &r.PortOfLoading, &r.PerilCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitPerilByApprovedFlag returns every transit peril matching the approved flag.
func (s *Store) FindTransitPerilByApprovedFlag(ctx context.Context, approvedFlag bool) ([]TransitPeril, error) {
	const q = `SELECT peril_no, transit_ref, created_by, port_of_loading, peril_code, approved_flag
		FROM qnm.transit_peril WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPerilByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []TransitPeril
	for rows.Next() {
		var r TransitPeril
		if err := rows.Scan(&r.PerilNo, &r.TransitRef, &r.CreatedBy, &r.PortOfLoading, &r.PerilCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitPerilByCargoClass returns every transit peril matching the cargo class.
func (s *Store) FindTransitPerilByCargoClass(ctx context.Context, cargoClass string) ([]TransitPeril, error) {
	const q = `SELECT peril_no, transit_ref, created_by, port_of_loading, peril_code, approved_flag
		FROM qnm.transit_peril WHERE cargo_class = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPerilByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []TransitPeril
	for rows.Next() {
		var r TransitPeril
		if err := rows.Scan(&r.PerilNo, &r.TransitRef, &r.CreatedBy, &r.PortOfLoading, &r.PerilCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitPerilByTransitRef returns every transit peril matching the transit ref.
func (s *Store) FindTransitPerilByTransitRef(ctx context.Context, transitRef string) ([]TransitPeril, error) {
	const q = `SELECT peril_no, transit_ref, created_by, port_of_loading, peril_code, approved_flag
		FROM qnm.transit_peril WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPerilByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []TransitPeril
	for rows.Next() {
		var r TransitPeril
		if err := rows.Scan(&r.PerilNo, &r.TransitRef, &r.CreatedBy, &r.PortOfLoading, &r.PerilCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitPerilByPerilNo2 returns every transit peril matching the peril no.
func (s *Store) FindTransitPerilByPerilNo2(ctx context.Context, perilNo string) ([]TransitPeril, error) {
	const q = `SELECT peril_no, transit_ref, created_by, port_of_loading, peril_code, approved_flag
		FROM qnm.transit_peril WHERE peril_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPerilByPerilNo2: %w", err)
	}
	defer rows.Close()
	var out []TransitPeril
	for rows.Next() {
		var r TransitPeril
		if err := rows.Scan(&r.PerilNo, &r.TransitRef, &r.CreatedBy, &r.PortOfLoading, &r.PerilCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitPerilWithinAppetite allocates transit peril for the monthly bordereau.
func IsTransitPerilWithinAppetite(amount float64, ceiling float64) bool {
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

// FindTransitPerilByCreatedTs returns every transit peril matching the created ts.
func (s *Store) FindTransitPerilByCreatedTs(ctx context.Context, createdTs time.Time) ([]TransitPeril, error) {
	const q = `SELECT peril_no, transit_ref, created_by, port_of_loading, peril_code, approved_flag
		FROM qnm.transit_peril WHERE created_ts = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindTransitPerilByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []TransitPeril
	for rows.Next() {
		var r TransitPeril
		if err := rows.Scan(&r.PerilNo, &r.TransitRef, &r.CreatedBy, &r.PortOfLoading, &r.PerilCode, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

