// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectbordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectBordereauByBordereauNo returns every emea project bordereau matching the bordereau no.
func (s *Store) FindEmeaProjectBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]EmeaProjectBordereau, error) {
	const q = `SELECT bordereau_no, project_ref, line_count, effective_date, tax_amount, port_of_loading
		FROM qnm.emea_project_bordereau WHERE bordereau_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectBordereau
	for rows.Next() {
		var r EmeaProjectBordereau
		if err := rows.Scan(&r.BordereauNo, &r.ProjectRef, &r.LineCount, &r.EffectiveDate, &r.TaxAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectBordereauWithinAuthority3 enriches emea project bordereau when the surveyor report arrives.
func IsEmeaProjectBordereauWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBordereauWithinTolerance3 posts emea project bordereau for sanction screening.
func IsEmeaProjectBordereauWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaProjectBordereauByApprovedFlag returns every emea project bordereau matching the approved flag.
func (s *Store) FindEmeaProjectBordereauByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaProjectBordereau, error) {
	const q = `SELECT bordereau_no, project_ref, line_count, effective_date, tax_amount, port_of_loading
		FROM qnm.emea_project_bordereau WHERE approved_flag = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectBordereauByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectBordereau
	for rows.Next() {
		var r EmeaProjectBordereau
		if err := rows.Scan(&r.BordereauNo, &r.ProjectRef, &r.LineCount, &r.EffectiveDate, &r.TaxAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

