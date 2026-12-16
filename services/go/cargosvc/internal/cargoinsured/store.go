// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoinsured

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo insured data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoInsuredByInsuredNo returns every cargo insured matching the insured no.
func (s *Store) FindCargoInsuredByInsuredNo(ctx context.Context, insuredNo string) ([]CargoInsured, error) {
	const q = `SELECT insured_no, cargo_ref, updated_ts, country_code, vessel_name, broker_ref
		FROM qnm.cargo_insured WHERE insured_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoInsuredByInsuredNo: %w", err)
	}
	defer rows.Close()
	var out []CargoInsured
	for rows.Next() {
		var r CargoInsured
		if err := rows.Scan(&r.InsuredNo, &r.CargoRef, &r.UpdatedTs, &r.CountryCode, &r.VesselName, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoInsuredWithinTolerance2 posts cargo insured before it reaches the ledger.
func IsCargoInsuredWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindCargoInsuredByCargoRef returns every cargo insured matching the cargo ref.
func (s *Store) FindCargoInsuredByCargoRef(ctx context.Context, cargoRef string) ([]CargoInsured, error) {
	const q = `SELECT insured_no, cargo_ref, updated_ts, country_code, vessel_name, broker_ref
		FROM qnm.cargo_insured WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoInsuredByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []CargoInsured
	for rows.Next() {
		var r CargoInsured
		if err := rows.Scan(&r.InsuredNo, &r.CargoRef, &r.UpdatedTs, &r.CountryCode, &r.VesselName, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoInsuredBySumInsured returns every cargo insured matching the sum insured.
func (s *Store) FindCargoInsuredBySumInsured(ctx context.Context, sumInsured float64) ([]CargoInsured, error) {
	const q = `SELECT insured_no, cargo_ref, updated_ts, country_code, vessel_name, broker_ref
		FROM qnm.cargo_insured WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindCargoInsuredBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []CargoInsured
	for rows.Next() {
		var r CargoInsured
		if err := rows.Scan(&r.InsuredNo, &r.CargoRef, &r.UpdatedTs, &r.CountryCode, &r.VesselName, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

