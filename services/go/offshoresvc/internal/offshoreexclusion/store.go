// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreExclusionByExclusionNo returns every offshore exclusion matching the exclusion no.
func (s *Store) FindOffshoreExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]OffshoreExclusion, error) {
	const q = `SELECT exclusion_no, offshore_ref, created_by, contact_email, deductible_amount, peril_code
		FROM qnm.offshore_exclusion WHERE exclusion_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreExclusion
	for rows.Next() {
		var r OffshoreExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.OffshoreRef, &r.CreatedBy, &r.ContactEmail, &r.DeductibleAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreExclusionByInsuredName returns every offshore exclusion matching the insured name.
func (s *Store) FindOffshoreExclusionByInsuredName(ctx context.Context, insuredName string) ([]OffshoreExclusion, error) {
	const q = `SELECT exclusion_no, offshore_ref, created_by, contact_email, deductible_amount, peril_code
		FROM qnm.offshore_exclusion WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreExclusionByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []OffshoreExclusion
	for rows.Next() {
		var r OffshoreExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.OffshoreRef, &r.CreatedBy, &r.ContactEmail, &r.DeductibleAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreExclusionByInsuredName2 returns every offshore exclusion matching the insured name.
func (s *Store) FindOffshoreExclusionByInsuredName2(ctx context.Context, insuredName string) ([]OffshoreExclusion, error) {
	const q = `SELECT exclusion_no, offshore_ref, created_by, contact_email, deductible_amount, peril_code
		FROM qnm.offshore_exclusion WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreExclusionByInsuredName2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreExclusion
	for rows.Next() {
		var r OffshoreExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.OffshoreRef, &r.CreatedBy, &r.ContactEmail, &r.DeductibleAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreExclusionWithinAuthority enriches offshore exclusion ahead of the audit cut-off.
func IsOffshoreExclusionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreExclusionWithinLimit allocates offshore exclusion before it reaches the ledger.
func IsOffshoreExclusionWithinLimit(amount float64, ceiling float64) bool {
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

