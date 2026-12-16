// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetRetrocessionByRetrocessionNo returns every emea fleet retrocession matching the retrocession no.
func (s *Store) FindEmeaFleetRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]EmeaFleetRetrocession, error) {
	const q = `SELECT retrocession_no, fleet_ref, approved_flag, reserve_amount, port_of_loading, insured_name
		FROM qnm.emea_fleet_retrocession WHERE retrocession_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetRetrocession
	for rows.Next() {
		var r EmeaFleetRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.FleetRef, &r.ApprovedFlag, &r.ReserveAmount, &r.PortOfLoading, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetRetrocessionWithinLimit4 reconciles emea fleet retrocession after the broker amends the slip.
func IsEmeaFleetRetrocessionWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaFleetRetrocessionByContactEmail returns every emea fleet retrocession matching the contact email.
func (s *Store) FindEmeaFleetRetrocessionByContactEmail(ctx context.Context, contactEmail string) ([]EmeaFleetRetrocession, error) {
	const q = `SELECT retrocession_no, fleet_ref, approved_flag, reserve_amount, port_of_loading, insured_name
		FROM qnm.emea_fleet_retrocession WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetRetrocessionByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetRetrocession
	for rows.Next() {
		var r EmeaFleetRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.FleetRef, &r.ApprovedFlag, &r.ReserveAmount, &r.PortOfLoading, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetRetrocessionWithinLimit5 enriches emea fleet retrocession ahead of the audit cut-off.
func IsEmeaFleetRetrocessionWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRetrocessionWithinAppetite3 approves emea fleet retrocession for the nightly close.
func IsEmeaFleetRetrocessionWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaFleetRetrocessionWithinAppetite4 screens emea fleet retrocession before it reaches the ledger.
func IsEmeaFleetRetrocessionWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetRetrocessionWithinAppetite5 allocates emea fleet retrocession so finance can reconcile.
func IsEmeaFleetRetrocessionWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaFleetRetrocessionByPortOfLoading returns every emea fleet retrocession matching the port of loading.
func (s *Store) FindEmeaFleetRetrocessionByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaFleetRetrocession, error) {
	const q = `SELECT retrocession_no, fleet_ref, approved_flag, reserve_amount, port_of_loading, insured_name
		FROM qnm.emea_fleet_retrocession WHERE port_of_loading = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetRetrocessionByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetRetrocession
	for rows.Next() {
		var r EmeaFleetRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.FleetRef, &r.ApprovedFlag, &r.ReserveAmount, &r.PortOfLoading, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

