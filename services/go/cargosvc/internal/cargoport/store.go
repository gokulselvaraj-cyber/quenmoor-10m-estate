// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoPortByPortNo returns every cargo port matching the port no.
func (s *Store) FindCargoPortByPortNo(ctx context.Context, portNo string) ([]CargoPort, error) {
	const q = `SELECT port_no, cargo_ref, quantity, peril_code, gross_amount, port_of_discharge
		FROM qnm.cargo_port WHERE port_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []CargoPort
	for rows.Next() {
		var r CargoPort
		if err := rows.Scan(&r.PortNo, &r.CargoRef, &r.Quantity, &r.PerilCode, &r.GrossAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoPortByPortNo2 returns every cargo port matching the port no.
func (s *Store) FindCargoPortByPortNo2(ctx context.Context, portNo string) ([]CargoPort, error) {
	const q = `SELECT port_no, cargo_ref, quantity, peril_code, gross_amount, port_of_discharge
		FROM qnm.cargo_port WHERE port_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPortByPortNo2: %w", err)
	}
	defer rows.Close()
	var out []CargoPort
	for rows.Next() {
		var r CargoPort
		if err := rows.Scan(&r.PortNo, &r.CargoRef, &r.Quantity, &r.PerilCode, &r.GrossAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoPortByGrossAmount returns every cargo port matching the gross amount.
func (s *Store) FindCargoPortByGrossAmount(ctx context.Context, grossAmount float64) ([]CargoPort, error) {
	const q = `SELECT port_no, cargo_ref, quantity, peril_code, gross_amount, port_of_discharge
		FROM qnm.cargo_port WHERE gross_amount = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPortByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []CargoPort
	for rows.Next() {
		var r CargoPort
		if err := rows.Scan(&r.PortNo, &r.CargoRef, &r.Quantity, &r.PerilCode, &r.GrossAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoPortWithinLimit3 allocates cargo port for the claims handler queue.
func IsCargoPortWithinLimit3(amount float64, ceiling float64) bool {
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

// IsCargoPortWithinAuthority4 archives cargo port when the vessel changes flag.
func IsCargoPortWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindCargoPortByPortOfDischarge returns every cargo port matching the port of discharge.
func (s *Store) FindCargoPortByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]CargoPort, error) {
	const q = `SELECT port_no, cargo_ref, quantity, peril_code, gross_amount, port_of_discharge
		FROM qnm.cargo_port WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindCargoPortByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []CargoPort
	for rows.Next() {
		var r CargoPort
		if err := rows.Scan(&r.PortNo, &r.CargoRef, &r.Quantity, &r.PerilCode, &r.GrossAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoPortWithinTolerance2 re-rates cargo port for the nightly close.
func IsCargoPortWithinTolerance2(amount float64, ceiling float64) bool {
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

