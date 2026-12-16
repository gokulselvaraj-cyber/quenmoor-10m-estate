// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac marine insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacMarineInsuredByInsuredNo returns every apac marine insured matching the insured no.
func (s *Store) FindApacMarineInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]ApacMarineInsured, error) {
	const q = `SELECT insured_no, marine_ref, vessel_name, quantity, surveyor_ref, updated_ts
		FROM qnm.apac_marine_insured WHERE insured_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineInsured
	for rows.Next() {
		var r ApacMarineInsured
		if err := rows.Scan(&r.InsuredNo, &r.MarineRef, &r.VesselName, &r.Quantity, &r.SurveyorRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineInsuredWithinAppetite3 recalculates apac marine insured when the surveyor report arrives.
func IsApacMarineInsuredWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacMarineInsuredWithinLimit2 approves apac marine insured before it reaches the ledger.
func IsApacMarineInsuredWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacMarineInsuredWithinTolerance2 allocates apac marine insured for the nightly close.
func IsApacMarineInsuredWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindApacMarineInsuredByInsuredNo2 returns every apac marine insured matching the insured no.
func (s *Store) FindApacMarineInsuredByInsuredNo2(ctx context.Context, insuredNo string) ([]ApacMarineInsured, error) {
	const q = `SELECT insured_no, marine_ref, vessel_name, quantity, surveyor_ref, updated_ts
		FROM qnm.apac_marine_insured WHERE insured_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineInsuredByInsuredNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineInsured
	for rows.Next() {
		var r ApacMarineInsured
		if err := rows.Scan(&r.InsuredNo, &r.MarineRef, &r.VesselName, &r.Quantity, &r.SurveyorRef, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineInsuredWithinTolerance3 reports on apac marine insured for the monthly bordereau.
func IsApacMarineInsuredWithinTolerance3(amount float64, ceiling float64) bool {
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

