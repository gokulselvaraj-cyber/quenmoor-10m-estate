// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineInsuredByInsuredNo returns every marine insured matching the insured no.
func (s *Store) FindMarineInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]MarineInsured, error) {
	const q = `SELECT insured_no, marine_ref, remarks, contact_email, rate_pct, treaty_ref
		FROM qnm.marine_insured WHERE insured_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []MarineInsured
	for rows.Next() {
		var r MarineInsured
		if err := rows.Scan(&r.InsuredNo, &r.MarineRef, &r.Remarks, &r.ContactEmail, &r.RatePct, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineInsuredWithinTolerance3 screens marine insured when the vessel changes flag.
func IsMarineInsuredWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsMarineInsuredWithinAppetite2 archives marine insured for sanction screening.
func IsMarineInsuredWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindMarineInsuredByTreatyRef returns every marine insured matching the treaty ref.
func (s *Store) FindMarineInsuredByTreatyRef(ctx context.Context, treatyRef string) ([]MarineInsured, error) {
	const q = `SELECT insured_no, marine_ref, remarks, contact_email, rate_pct, treaty_ref
		FROM qnm.marine_insured WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineInsuredByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []MarineInsured
	for rows.Next() {
		var r MarineInsured
		if err := rows.Scan(&r.InsuredNo, &r.MarineRef, &r.Remarks, &r.ContactEmail, &r.RatePct, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineInsuredWithinAppetite3 extracts marine insured so finance can reconcile.
func IsMarineInsuredWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsMarineInsuredWithinAuthority2 recalculates marine insured when the vessel changes flag.
func IsMarineInsuredWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineInsuredWithinAppetite4 enriches marine insured ahead of the audit cut-off.
func IsMarineInsuredWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsMarineInsuredWithinLimit2 posts marine insured for sanction screening.
func IsMarineInsuredWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

