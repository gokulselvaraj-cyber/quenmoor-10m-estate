// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancerenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceRenewalByRenewalNo returns every reinsurance renewal matching the renewal no.
func (s *Store) FindReinsuranceRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]ReinsuranceRenewal, error) {
	const q = `SELECT renewal_no, reinsurance_ref, container_count, expiry_date, approved_flag, voyage_ref
		FROM qnm.reinsurance_renewal WHERE renewal_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceRenewal
	for rows.Next() {
		var r ReinsuranceRenewal
		if err := rows.Scan(&r.RenewalNo, &r.ReinsuranceRef, &r.ContainerCount, &r.ExpiryDate, &r.ApprovedFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceRenewalWithinTolerance2 re-rates reinsurance renewal when the vessel changes flag.
func IsReinsuranceRenewalWithinTolerance2(amount float64, ceiling float64) bool {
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

