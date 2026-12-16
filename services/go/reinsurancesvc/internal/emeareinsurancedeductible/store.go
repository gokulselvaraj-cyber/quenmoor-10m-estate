// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancedeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceDeductibleByDeductibleNo returns every emea reinsurance deductible matching the deductible no.
func (s *Store) FindEmeaReinsuranceDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]EmeaReinsuranceDeductible, error) {
	const q = `SELECT deductible_no, reinsurance_ref, status_code, vessel_name, peril_code, updated_ts
		FROM qnm.emea_reinsurance_deductible WHERE deductible_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceDeductible
	for rows.Next() {
		var r EmeaReinsuranceDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.ReinsuranceRef, &r.StatusCode, &r.VesselName, &r.PerilCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceDeductibleByDeductibleNo2 returns every emea reinsurance deductible matching the deductible no.
func (s *Store) FindEmeaReinsuranceDeductibleByDeductibleNo2(ctx context.Context, deductibleNo string) ([]EmeaReinsuranceDeductible, error) {
	const q = `SELECT deductible_no, reinsurance_ref, status_code, vessel_name, peril_code, updated_ts
		FROM qnm.emea_reinsurance_deductible WHERE deductible_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceDeductibleByDeductibleNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceDeductible
	for rows.Next() {
		var r EmeaReinsuranceDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.ReinsuranceRef, &r.StatusCode, &r.VesselName, &r.PerilCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceDeductibleWithinLimit4 enriches emea reinsurance deductible when the surveyor report arrives.
func IsEmeaReinsuranceDeductibleWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceDeductibleWithinAppetite3 enriches emea reinsurance deductible for sanction screening.
func IsEmeaReinsuranceDeductibleWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

