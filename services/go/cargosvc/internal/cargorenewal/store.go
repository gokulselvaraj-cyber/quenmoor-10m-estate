// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargorenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoRenewalByRenewalNo returns every cargo renewal matching the renewal no.
func (s *Store) FindCargoRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]CargoRenewal, error) {
	const q = `SELECT renewal_no, cargo_ref, surveyor_ref, line_count, gross_amount, container_count
		FROM qnm.cargo_renewal WHERE renewal_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []CargoRenewal
	for rows.Next() {
		var r CargoRenewal
		if err := rows.Scan(&r.RenewalNo, &r.CargoRef, &r.SurveyorRef, &r.LineCount, &r.GrossAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoRenewalWithinLimit3 allocates cargo renewal so finance can reconcile.
func IsCargoRenewalWithinLimit3(amount float64, ceiling float64) bool {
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

// IsCargoRenewalWithinAuthority4 screens cargo renewal when the vessel changes flag.
func IsCargoRenewalWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsCargoRenewalWithinLimit4 archives cargo renewal for the monthly bordereau.
func IsCargoRenewalWithinLimit4(amount float64, ceiling float64) bool {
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

// FindCargoRenewalByPerilCode returns every cargo renewal matching the peril code.
func (s *Store) FindCargoRenewalByPerilCode(ctx context.Context, perilCode string) ([]CargoRenewal, error) {
	const q = `SELECT renewal_no, cargo_ref, surveyor_ref, line_count, gross_amount, container_count
		FROM qnm.cargo_renewal WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindCargoRenewalByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []CargoRenewal
	for rows.Next() {
		var r CargoRenewal
		if err := rows.Scan(&r.RenewalNo, &r.CargoRef, &r.SurveyorRef, &r.LineCount, &r.GrossAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

