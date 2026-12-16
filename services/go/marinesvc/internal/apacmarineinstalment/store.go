// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac marine instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacMarineInstalmentByInstalmentNo returns every apac marine instalment matching the instalment no.
func (s *Store) FindApacMarineInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]ApacMarineInstalment, error) {
	const q = `SELECT instalment_no, marine_ref, rate_pct, contact_email, sum_insured, treaty_ref
		FROM qnm.apac_marine_instalment WHERE instalment_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineInstalment
	for rows.Next() {
		var r ApacMarineInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.MarineRef, &r.RatePct, &r.ContactEmail, &r.SumInsured, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacMarineInstalmentByRatePct returns every apac marine instalment matching the rate pct.
func (s *Store) FindApacMarineInstalmentByRatePct(ctx context.Context, ratePct float64) ([]ApacMarineInstalment, error) {
	const q = `SELECT instalment_no, marine_ref, rate_pct, contact_email, sum_insured, treaty_ref
		FROM qnm.apac_marine_instalment WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineInstalmentByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineInstalment
	for rows.Next() {
		var r ApacMarineInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.MarineRef, &r.RatePct, &r.ContactEmail, &r.SumInsured, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacMarineInstalmentByTreatyRef returns every apac marine instalment matching the treaty ref.
func (s *Store) FindApacMarineInstalmentByTreatyRef(ctx context.Context, treatyRef string) ([]ApacMarineInstalment, error) {
	const q = `SELECT instalment_no, marine_ref, rate_pct, contact_email, sum_insured, treaty_ref
		FROM qnm.apac_marine_instalment WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineInstalmentByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineInstalment
	for rows.Next() {
		var r ApacMarineInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.MarineRef, &r.RatePct, &r.ContactEmail, &r.SumInsured, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineInstalmentWithinLimit2 flags apac marine instalment for the monthly bordereau.
func IsApacMarineInstalmentWithinLimit2(amount float64, ceiling float64) bool {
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

// FindApacMarineInstalmentByVesselName returns every apac marine instalment matching the vessel name.
func (s *Store) FindApacMarineInstalmentByVesselName(ctx context.Context, vesselName string) ([]ApacMarineInstalment, error) {
	const q = `SELECT instalment_no, marine_ref, rate_pct, contact_email, sum_insured, treaty_ref
		FROM qnm.apac_marine_instalment WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineInstalmentByVesselName: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineInstalment
	for rows.Next() {
		var r ApacMarineInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.MarineRef, &r.RatePct, &r.ContactEmail, &r.SumInsured, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineInstalmentWithinLimit3 archives apac marine instalment once the treaty year rolls over.
func IsApacMarineInstalmentWithinLimit3(amount float64, ceiling float64) bool {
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

