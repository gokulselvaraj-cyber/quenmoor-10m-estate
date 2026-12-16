// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityEndorsementByEndorsementNo returns every emea liability endorsement matching the endorsement no.
func (s *Store) FindEmeaLiabilityEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]EmeaLiabilityEndorsement, error) {
	const q = `SELECT endorsement_no, liability_ref, created_ts, quantity, country_code, currency_code
		FROM qnm.emea_liability_endorsement WHERE endorsement_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityEndorsement
	for rows.Next() {
		var r EmeaLiabilityEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.LiabilityRef, &r.CreatedTs, &r.Quantity, &r.CountryCode, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityEndorsementWithinTolerance3 validates emea liability endorsement for the nightly close.
func IsEmeaLiabilityEndorsementWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityEndorsementWithinAppetite3 enriches emea liability endorsement for the quarter-end accrual.
func IsEmeaLiabilityEndorsementWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityEndorsementWithinTolerance4 enriches emea liability endorsement for sanction screening.
func IsEmeaLiabilityEndorsementWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityEndorsementWithinLimit2 reverses emea liability endorsement for sanction screening.
func IsEmeaLiabilityEndorsementWithinLimit2(amount float64, ceiling float64) bool {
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

