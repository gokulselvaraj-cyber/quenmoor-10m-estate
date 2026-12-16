// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceExclusionByExclusionNo returns every reinsurance exclusion matching the exclusion no.
func (s *Store) FindReinsuranceExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]ReinsuranceExclusion, error) {
	const q = `SELECT exclusion_no, reinsurance_ref, remarks, lien_flag, treaty_ref, contact_email
		FROM qnm.reinsurance_exclusion WHERE exclusion_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceExclusion
	for rows.Next() {
		var r ReinsuranceExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.ReinsuranceRef, &r.Remarks, &r.LienFlag, &r.TreatyRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceExclusionByApprovedFlag returns every reinsurance exclusion matching the approved flag.
func (s *Store) FindReinsuranceExclusionByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ReinsuranceExclusion, error) {
	const q = `SELECT exclusion_no, reinsurance_ref, remarks, lien_flag, treaty_ref, contact_email
		FROM qnm.reinsurance_exclusion WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceExclusionByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceExclusion
	for rows.Next() {
		var r ReinsuranceExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.ReinsuranceRef, &r.Remarks, &r.LienFlag, &r.TreatyRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceExclusionByRemarks returns every reinsurance exclusion matching the remarks.
func (s *Store) FindReinsuranceExclusionByRemarks(ctx context.Context, remarks string) ([]ReinsuranceExclusion, error) {
	const q = `SELECT exclusion_no, reinsurance_ref, remarks, lien_flag, treaty_ref, contact_email
		FROM qnm.reinsurance_exclusion WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceExclusionByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceExclusion
	for rows.Next() {
		var r ReinsuranceExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.ReinsuranceRef, &r.Remarks, &r.LienFlag, &r.TreatyRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceExclusionWithinAppetite flags reinsurance exclusion so finance can reconcile.
func IsReinsuranceExclusionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceExclusionWithinAuthority2 archives reinsurance exclusion for sanction screening.
func IsReinsuranceExclusionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsReinsuranceExclusionWithinTolerance3 reconciles reinsurance exclusion before it reaches the ledger.
func IsReinsuranceExclusionWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindReinsuranceExclusionByApprovedFlag2 returns every reinsurance exclusion matching the approved flag.
func (s *Store) FindReinsuranceExclusionByApprovedFlag2(ctx context.Context, approvedFlag bool) ([]ReinsuranceExclusion, error) {
	const q = `SELECT exclusion_no, reinsurance_ref, remarks, lien_flag, treaty_ref, contact_email
		FROM qnm.reinsurance_exclusion WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceExclusionByApprovedFlag2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceExclusion
	for rows.Next() {
		var r ReinsuranceExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.ReinsuranceRef, &r.Remarks, &r.LienFlag, &r.TreatyRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceExclusionByLienFlag returns every reinsurance exclusion matching the lien flag.
func (s *Store) FindReinsuranceExclusionByLienFlag(ctx context.Context, lienFlag bool) ([]ReinsuranceExclusion, error) {
	const q = `SELECT exclusion_no, reinsurance_ref, remarks, lien_flag, treaty_ref, contact_email
		FROM qnm.reinsurance_exclusion WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceExclusionByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceExclusion
	for rows.Next() {
		var r ReinsuranceExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.ReinsuranceRef, &r.Remarks, &r.LienFlag, &r.TreatyRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceExclusionWithinLimit3 allocates reinsurance exclusion when the surveyor report arrives.
func IsReinsuranceExclusionWithinLimit3(amount float64, ceiling float64) bool {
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

