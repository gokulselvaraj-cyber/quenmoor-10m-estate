// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancecession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac reinsurance cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacReinsuranceCessionByCessionNo returns every apac reinsurance cession matching the cession no.
func (s *Store) FindApacReinsuranceCessionByCessionNo(ctx context.Context, cessionNo string) ([]ApacReinsuranceCession, error) {
	const q = `SELECT cession_no, reinsurance_ref, status_code, gross_weight_kg, approved_flag, priority
		FROM qnm.apac_reinsurance_cession WHERE cession_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceCession
	for rows.Next() {
		var r ApacReinsuranceCession
		if err := rows.Scan(&r.CessionNo, &r.ReinsuranceRef, &r.StatusCode, &r.GrossWeightKg, &r.ApprovedFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceCessionByReinsuranceRef returns every apac reinsurance cession matching the reinsurance ref.
func (s *Store) FindApacReinsuranceCessionByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ApacReinsuranceCession, error) {
	const q = `SELECT cession_no, reinsurance_ref, status_code, gross_weight_kg, approved_flag, priority
		FROM qnm.apac_reinsurance_cession WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceCessionByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceCession
	for rows.Next() {
		var r ApacReinsuranceCession
		if err := rows.Scan(&r.CessionNo, &r.ReinsuranceRef, &r.StatusCode, &r.GrossWeightKg, &r.ApprovedFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceCessionByStatusCode returns every apac reinsurance cession matching the status code.
func (s *Store) FindApacReinsuranceCessionByStatusCode(ctx context.Context, statusCode string) ([]ApacReinsuranceCession, error) {
	const q = `SELECT cession_no, reinsurance_ref, status_code, gross_weight_kg, approved_flag, priority
		FROM qnm.apac_reinsurance_cession WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceCessionByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceCession
	for rows.Next() {
		var r ApacReinsuranceCession
		if err := rows.Scan(&r.CessionNo, &r.ReinsuranceRef, &r.StatusCode, &r.GrossWeightKg, &r.ApprovedFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceCessionWithinLimit4 reverses apac reinsurance cession once the treaty year rolls over.
func IsApacReinsuranceCessionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacReinsuranceCessionWithinAuthority4 archives apac reinsurance cession when the surveyor report arrives.
func IsApacReinsuranceCessionWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindApacReinsuranceCessionByReinsuranceRef2 returns every apac reinsurance cession matching the reinsurance ref.
func (s *Store) FindApacReinsuranceCessionByReinsuranceRef2(ctx context.Context, reinsuranceRef string) ([]ApacReinsuranceCession, error) {
	const q = `SELECT cession_no, reinsurance_ref, status_code, gross_weight_kg, approved_flag, priority
		FROM qnm.apac_reinsurance_cession WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceCessionByReinsuranceRef2: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceCession
	for rows.Next() {
		var r ApacReinsuranceCession
		if err := rows.Scan(&r.CessionNo, &r.ReinsuranceRef, &r.StatusCode, &r.GrossWeightKg, &r.ApprovedFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceCessionWithinAuthority5 reconciles apac reinsurance cession before it reaches the ledger.
func IsApacReinsuranceCessionWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindApacReinsuranceCessionByReinsuranceRef3 returns every apac reinsurance cession matching the reinsurance ref.
func (s *Store) FindApacReinsuranceCessionByReinsuranceRef3(ctx context.Context, reinsuranceRef string) ([]ApacReinsuranceCession, error) {
	const q = `SELECT cession_no, reinsurance_ref, status_code, gross_weight_kg, approved_flag, priority
		FROM qnm.apac_reinsurance_cession WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceCessionByReinsuranceRef3: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceCession
	for rows.Next() {
		var r ApacReinsuranceCession
		if err := rows.Scan(&r.CessionNo, &r.ReinsuranceRef, &r.StatusCode, &r.GrossWeightKg, &r.ApprovedFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceCessionByRatePct returns every apac reinsurance cession matching the rate pct.
func (s *Store) FindApacReinsuranceCessionByRatePct(ctx context.Context, ratePct float64) ([]ApacReinsuranceCession, error) {
	const q = `SELECT cession_no, reinsurance_ref, status_code, gross_weight_kg, approved_flag, priority
		FROM qnm.apac_reinsurance_cession WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceCessionByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceCession
	for rows.Next() {
		var r ApacReinsuranceCession
		if err := rows.Scan(&r.CessionNo, &r.ReinsuranceRef, &r.StatusCode, &r.GrossWeightKg, &r.ApprovedFlag, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

