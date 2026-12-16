// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectcession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectCessionByCessionNo returns every emea project cession matching the cession no.
func (s *Store) FindEmeaProjectCessionByCessionNo(ctx context.Context, cessionNo string) ([]EmeaProjectCession, error) {
	const q = `SELECT cession_no, project_ref, deductible_amount, port_of_loading, country_code, created_by
		FROM qnm.emea_project_cession WHERE cession_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCession
	for rows.Next() {
		var r EmeaProjectCession
		if err := rows.Scan(&r.CessionNo, &r.ProjectRef, &r.DeductibleAmount, &r.PortOfLoading, &r.CountryCode, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectCessionWithinTolerance2 recalculates emea project cession for the claims handler queue.
func IsEmeaProjectCessionWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

