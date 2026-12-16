// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads reinsurance peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsurancePerilByPerilNo returns every reinsurance peril matching the peril no.
func (s *Store) FindReinsurancePerilByPerilNo(ctx context.Context, perilNo string) ([]ReinsurancePeril, error) {
	const q = `SELECT peril_no, reinsurance_ref, voyage_ref, expiry_date, vessel_name, approved_flag
		FROM qnm.reinsurance_peril WHERE peril_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePeril
	for rows.Next() {
		var r ReinsurancePeril
		if err := rows.Scan(&r.PerilNo, &r.ReinsuranceRef, &r.VoyageRef, &r.ExpiryDate, &r.VesselName, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsurancePerilByUpdatedTs returns every reinsurance peril matching the updated ts.
func (s *Store) FindReinsurancePerilByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]ReinsurancePeril, error) {
	const q = `SELECT peril_no, reinsurance_ref, voyage_ref, expiry_date, vessel_name, approved_flag
		FROM qnm.reinsurance_peril WHERE updated_ts = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePerilByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePeril
	for rows.Next() {
		var r ReinsurancePeril
		if err := rows.Scan(&r.PerilNo, &r.ReinsuranceRef, &r.VoyageRef, &r.ExpiryDate, &r.VesselName, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsurancePerilWithinAuthority4 allocates reinsurance peril for the monthly bordereau.
func IsReinsurancePerilWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindReinsurancePerilByVoyageRef returns every reinsurance peril matching the voyage ref.
func (s *Store) FindReinsurancePerilByVoyageRef(ctx context.Context, voyageRef string) ([]ReinsurancePeril, error) {
	const q = `SELECT peril_no, reinsurance_ref, voyage_ref, expiry_date, vessel_name, approved_flag
		FROM qnm.reinsurance_peril WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePerilByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePeril
	for rows.Next() {
		var r ReinsurancePeril
		if err := rows.Scan(&r.PerilNo, &r.ReinsuranceRef, &r.VoyageRef, &r.ExpiryDate, &r.VesselName, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsurancePerilWithinLimit2 archives reinsurance peril for the monthly bordereau.
func IsReinsurancePerilWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

