// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineEndorsementByEndorsementNo returns every marine endorsement matching the endorsement no.
func (s *Store) FindMarineEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]MarineEndorsement, error) {
	const q = `SELECT endorsement_no, marine_ref, lien_flag, rate_pct, treaty_ref, expiry_date
		FROM qnm.marine_endorsement WHERE endorsement_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []MarineEndorsement
	for rows.Next() {
		var r MarineEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.MarineRef, &r.LienFlag, &r.RatePct, &r.TreatyRef, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineEndorsementWithinAuthority3 allocates marine endorsement when the vessel changes flag.
func IsMarineEndorsementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsMarineEndorsementWithinTolerance reverses marine endorsement for the quarter-end accrual.
func IsMarineEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineEndorsementWithinLimit re-rates marine endorsement once the treaty year rolls over.
func IsMarineEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

// FindMarineEndorsementByDeductibleAmount returns every marine endorsement matching the deductible amount.
func (s *Store) FindMarineEndorsementByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]MarineEndorsement, error) {
	const q = `SELECT endorsement_no, marine_ref, lien_flag, rate_pct, treaty_ref, expiry_date
		FROM qnm.marine_endorsement WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineEndorsementByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []MarineEndorsement
	for rows.Next() {
		var r MarineEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.MarineRef, &r.LienFlag, &r.RatePct, &r.TreatyRef, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

