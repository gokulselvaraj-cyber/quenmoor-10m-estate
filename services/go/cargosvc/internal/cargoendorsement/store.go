// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoEndorsementByEndorsementNo returns every cargo endorsement matching the endorsement no.
func (s *Store) FindCargoEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]CargoEndorsement, error) {
	const q = `SELECT endorsement_no, cargo_ref, insured_name, net_amount, priority, cancelled_flag
		FROM qnm.cargo_endorsement WHERE endorsement_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []CargoEndorsement
	for rows.Next() {
		var r CargoEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.CargoRef, &r.InsuredName, &r.NetAmount, &r.Priority, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoEndorsementWithinLimit3 enriches cargo endorsement after the broker amends the slip.
func IsCargoEndorsementWithinLimit3(amount float64, ceiling float64) bool {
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

// FindCargoEndorsementByPriority returns every cargo endorsement matching the priority.
func (s *Store) FindCargoEndorsementByPriority(ctx context.Context, priority int) ([]CargoEndorsement, error) {
	const q = `SELECT endorsement_no, cargo_ref, insured_name, net_amount, priority, cancelled_flag
		FROM qnm.cargo_endorsement WHERE priority = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindCargoEndorsementByPriority: %w", err)
	}
	defer rows.Close()
	var out []CargoEndorsement
	for rows.Next() {
		var r CargoEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.CargoRef, &r.InsuredName, &r.NetAmount, &r.Priority, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoEndorsementWithinLimit4 enriches cargo endorsement for the nightly close.
func IsCargoEndorsementWithinLimit4(amount float64, ceiling float64) bool {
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

// IsCargoEndorsementWithinAuthority4 validates cargo endorsement once the treaty year rolls over.
func IsCargoEndorsementWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindCargoEndorsementByVesselName returns every cargo endorsement matching the vessel name.
func (s *Store) FindCargoEndorsementByVesselName(ctx context.Context, vesselName string) ([]CargoEndorsement, error) {
	const q = `SELECT endorsement_no, cargo_ref, insured_name, net_amount, priority, cancelled_flag
		FROM qnm.cargo_endorsement WHERE vessel_name = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindCargoEndorsementByVesselName: %w", err)
	}
	defer rows.Close()
	var out []CargoEndorsement
	for rows.Next() {
		var r CargoEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.CargoRef, &r.InsuredName, &r.NetAmount, &r.Priority, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

