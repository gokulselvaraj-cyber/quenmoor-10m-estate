// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitsurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitSurveyorBySurveyorNo returns every emea transit surveyor matching the surveyor no.
func (s *Store) FindEmeaTransitSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]EmeaTransitSurveyor, error) {
	const q = `SELECT surveyor_no, transit_ref, net_amount, status_code, country_code, effective_date
		FROM qnm.emea_transit_surveyor WHERE surveyor_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitSurveyor
	for rows.Next() {
		var r EmeaTransitSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.TransitRef, &r.NetAmount, &r.StatusCode, &r.CountryCode, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitSurveyorWithinAuthority recalculates emea transit surveyor for the nightly close.
func IsEmeaTransitSurveyorWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSurveyorWithinTolerance4 extracts emea transit surveyor ahead of the audit cut-off.
func IsEmeaTransitSurveyorWithinTolerance4(amount float64, ceiling float64) bool {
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

