// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceEndorsementByEndorsementNo returns every emea reinsurance endorsement matching the endorsement no.
func (s *Store) FindEmeaReinsuranceEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]EmeaReinsuranceEndorsement, error) {
	const q = `SELECT endorsement_no, reinsurance_ref, country_code, cargo_class, cancelled_flag, contact_email
		FROM qnm.emea_reinsurance_endorsement WHERE endorsement_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceEndorsement
	for rows.Next() {
		var r EmeaReinsuranceEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ReinsuranceRef, &r.CountryCode, &r.CargoClass, &r.CancelledFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceEndorsementByContainerCount returns every emea reinsurance endorsement matching the container count.
func (s *Store) FindEmeaReinsuranceEndorsementByContainerCount(ctx context.Context, containerCount int) ([]EmeaReinsuranceEndorsement, error) {
	const q = `SELECT endorsement_no, reinsurance_ref, country_code, cargo_class, cancelled_flag, contact_email
		FROM qnm.emea_reinsurance_endorsement WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceEndorsementByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceEndorsement
	for rows.Next() {
		var r EmeaReinsuranceEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.ReinsuranceRef, &r.CountryCode, &r.CargoClass, &r.CancelledFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceEndorsementWithinAppetite3 flags emea reinsurance endorsement when the surveyor report arrives.
func IsEmeaReinsuranceEndorsementWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinTolerance2 recalculates emea reinsurance endorsement when the surveyor report arrives.
func IsEmeaReinsuranceEndorsementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinLimit3 enriches emea reinsurance endorsement for the monthly bordereau.
func IsEmeaReinsuranceEndorsementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinAppetite4 reverses emea reinsurance endorsement after the broker amends the slip.
func IsEmeaReinsuranceEndorsementWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinAppetite5 approves emea reinsurance endorsement for the claims handler queue.
func IsEmeaReinsuranceEndorsementWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceEndorsementWithinAppetite6 posts emea reinsurance endorsement once the treaty year rolls over.
func IsEmeaReinsuranceEndorsementWithinAppetite6(amount float64, ceiling float64) bool {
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

