// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargobinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads cargo binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoBinderByBinderNo returns every cargo binder matching the binder no.
func (s *Store) FindCargoBinderByBinderNo(ctx context.Context, binderNo string) ([]CargoBinder, error) {
	const q = `SELECT binder_no, cargo_ref, container_count, status_code, contact_email, remarks
		FROM qnm.cargo_binder WHERE binder_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []CargoBinder
	for rows.Next() {
		var r CargoBinder
		if err := rows.Scan(&r.BinderNo, &r.CargoRef, &r.ContainerCount, &r.StatusCode, &r.ContactEmail, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoBinderByBinderNo2 returns every cargo binder matching the binder no.
func (s *Store) FindCargoBinderByBinderNo2(ctx context.Context, binderNo string) ([]CargoBinder, error) {
	const q = `SELECT binder_no, cargo_ref, container_count, status_code, contact_email, remarks
		FROM qnm.cargo_binder WHERE binder_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoBinderByBinderNo2: %w", err)
	}
	defer rows.Close()
	var out []CargoBinder
	for rows.Next() {
		var r CargoBinder
		if err := rows.Scan(&r.BinderNo, &r.CargoRef, &r.ContainerCount, &r.StatusCode, &r.ContactEmail, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoBinderByEffectiveDate returns every cargo binder matching the effective date.
func (s *Store) FindCargoBinderByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]CargoBinder, error) {
	const q = `SELECT binder_no, cargo_ref, container_count, status_code, contact_email, remarks
		FROM qnm.cargo_binder WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindCargoBinderByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []CargoBinder
	for rows.Next() {
		var r CargoBinder
		if err := rows.Scan(&r.BinderNo, &r.CargoRef, &r.ContainerCount, &r.StatusCode, &r.ContactEmail, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoBinderWithinAppetite archives cargo binder when the surveyor report arrives.
func IsCargoBinderWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoBinderWithinTolerance2 archives cargo binder after the broker amends the slip.
func IsCargoBinderWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsCargoBinderWithinAuthority3 extracts cargo binder for the monthly bordereau.
func IsCargoBinderWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindCargoBinderByPortOfDischarge returns every cargo binder matching the port of discharge.
func (s *Store) FindCargoBinderByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]CargoBinder, error) {
	const q = `SELECT binder_no, cargo_ref, container_count, status_code, contact_email, remarks
		FROM qnm.cargo_binder WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindCargoBinderByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []CargoBinder
	for rows.Next() {
		var r CargoBinder
		if err := rows.Scan(&r.BinderNo, &r.CargoRef, &r.ContainerCount, &r.StatusCode, &r.ContactEmail, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoBinderWithinTolerance3 flags cargo binder once the treaty year rolls over.
func IsCargoBinderWithinTolerance3(amount float64, ceiling float64) bool {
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

