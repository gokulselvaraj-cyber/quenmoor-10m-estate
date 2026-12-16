// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectInstalmentByInstalmentNo returns every project instalment matching the instalment no.
func (s *Store) FindProjectInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]ProjectInstalment, error) {
	const q = `SELECT instalment_no, project_ref, expiry_date, treaty_ref, country_code, surveyor_ref
		FROM qnm.project_instalment WHERE instalment_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectInstalment
	for rows.Next() {
		var r ProjectInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.ProjectRef, &r.ExpiryDate, &r.TreatyRef, &r.CountryCode, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectInstalmentWithinAppetite4 reverses project instalment for the monthly bordereau.
func IsProjectInstalmentWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsProjectInstalmentWithinLimit2 approves project instalment for the nightly close.
func IsProjectInstalmentWithinLimit2(amount float64, ceiling float64) bool {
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

