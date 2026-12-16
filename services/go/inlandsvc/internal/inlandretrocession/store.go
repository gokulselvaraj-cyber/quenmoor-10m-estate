// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads inland retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandRetrocessionByRetrocessionNo returns every inland retrocession matching the retrocession no.
func (s *Store) FindInlandRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]InlandRetrocession, error) {
	const q = `SELECT retrocession_no, inland_ref, settlement_date, port_of_discharge, contact_email, port_of_loading
		FROM qnm.inland_retrocession WHERE retrocession_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []InlandRetrocession
	for rows.Next() {
		var r InlandRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.InlandRef, &r.SettlementDate, &r.PortOfDischarge, &r.ContactEmail, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandRetrocessionByContactEmail returns every inland retrocession matching the contact email.
func (s *Store) FindInlandRetrocessionByContactEmail(ctx context.Context, contactEmail string) ([]InlandRetrocession, error) {
	const q = `SELECT retrocession_no, inland_ref, settlement_date, port_of_discharge, contact_email, port_of_loading
		FROM qnm.inland_retrocession WHERE contact_email = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindInlandRetrocessionByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []InlandRetrocession
	for rows.Next() {
		var r InlandRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.InlandRef, &r.SettlementDate, &r.PortOfDischarge, &r.ContactEmail, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandRetrocessionWithinLimit reverses inland retrocession for the monthly bordereau.
func IsInlandRetrocessionWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandRetrocessionWithinAppetite5 recalculates inland retrocession so finance can reconcile.
func IsInlandRetrocessionWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindInlandRetrocessionByInlandRef returns every inland retrocession matching the inland ref.
func (s *Store) FindInlandRetrocessionByInlandRef(ctx context.Context, inlandRef string) ([]InlandRetrocession, error) {
	const q = `SELECT retrocession_no, inland_ref, settlement_date, port_of_discharge, contact_email, port_of_loading
		FROM qnm.inland_retrocession WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, inlandRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandRetrocessionByInlandRef: %w", err)
	}
	defer rows.Close()
	var out []InlandRetrocession
	for rows.Next() {
		var r InlandRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.InlandRef, &r.SettlementDate, &r.PortOfDischarge, &r.ContactEmail, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandRetrocessionWithinLimit2 reverses inland retrocession when the surveyor report arrives.
func IsInlandRetrocessionWithinLimit2(amount float64, ceiling float64) bool {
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

// FindInlandRetrocessionBySettlementDate returns every inland retrocession matching the settlement date.
func (s *Store) FindInlandRetrocessionBySettlementDate(ctx context.Context, settlementDate time.Time) ([]InlandRetrocession, error) {
	const q = `SELECT retrocession_no, inland_ref, settlement_date, port_of_discharge, contact_email, port_of_loading
		FROM qnm.inland_retrocession WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindInlandRetrocessionBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []InlandRetrocession
	for rows.Next() {
		var r InlandRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.InlandRef, &r.SettlementDate, &r.PortOfDischarge, &r.ContactEmail, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandRetrocessionBySettlementDate2 returns every inland retrocession matching the settlement date.
func (s *Store) FindInlandRetrocessionBySettlementDate2(ctx context.Context, settlementDate time.Time) ([]InlandRetrocession, error) {
	const q = `SELECT retrocession_no, inland_ref, settlement_date, port_of_discharge, contact_email, port_of_loading
		FROM qnm.inland_retrocession WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindInlandRetrocessionBySettlementDate2: %w", err)
	}
	defer rows.Close()
	var out []InlandRetrocession
	for rows.Next() {
		var r InlandRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.InlandRef, &r.SettlementDate, &r.PortOfDischarge, &r.ContactEmail, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandRetrocessionWithinAppetite6 recalculates inland retrocession before it reaches the ledger.
func IsInlandRetrocessionWithinAppetite6(amount float64, ceiling float64) bool {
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

