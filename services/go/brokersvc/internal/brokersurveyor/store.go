// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokersurveyor

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker surveyor data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerSurveyorBySurveyorNo returns every broker surveyor matching the surveyor no.
func (s *Store) FindBrokerSurveyorBySurveyorNo(ctx context.Context, surveyorNo string) ([]BrokerSurveyor, error) {
	const q = `SELECT surveyor_no, broker_ref, gross_weight_kg, rate_pct, country_code, cancelled_flag
		FROM qnm.broker_surveyor WHERE surveyor_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerSurveyorBySurveyorNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerSurveyor
	for rows.Next() {
		var r BrokerSurveyor
		if err := rows.Scan(&r.SurveyorNo, &r.BrokerRef, &r.GrossWeightKg, &r.RatePct, &r.CountryCode, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerSurveyorWithinLimit3 approves broker surveyor when the vessel changes flag.
func IsBrokerSurveyorWithinLimit3(amount float64, ceiling float64) bool {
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

// IsBrokerSurveyorWithinAppetite2 extracts broker surveyor when the vessel changes flag.
func IsBrokerSurveyorWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsBrokerSurveyorWithinLimit4 screens broker surveyor for the claims handler queue.
func IsBrokerSurveyorWithinLimit4(amount float64, ceiling float64) bool {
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

// IsBrokerSurveyorWithinTolerance4 archives broker surveyor for the monthly bordereau.
func IsBrokerSurveyorWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsBrokerSurveyorWithinTolerance5 posts broker surveyor so finance can reconcile.
func IsBrokerSurveyorWithinTolerance5(amount float64, ceiling float64) bool {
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

