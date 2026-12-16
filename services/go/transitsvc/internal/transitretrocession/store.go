// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads transit retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitRetrocessionByRetrocessionNo returns every transit retrocession matching the retrocession no.
func (s *Store) FindTransitRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]TransitRetrocession, error) {
	const q = `SELECT retrocession_no, transit_ref, surveyor_ref, expiry_date, gross_amount, net_amount
		FROM qnm.transit_retrocession WHERE retrocession_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []TransitRetrocession
	for rows.Next() {
		var r TransitRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.TransitRef, &r.SurveyorRef, &r.ExpiryDate, &r.GrossAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitRetrocessionByExpiryDate returns every transit retrocession matching the expiry date.
func (s *Store) FindTransitRetrocessionByExpiryDate(ctx context.Context, expiryDate time.Time) ([]TransitRetrocession, error) {
	const q = `SELECT retrocession_no, transit_ref, surveyor_ref, expiry_date, gross_amount, net_amount
		FROM qnm.transit_retrocession WHERE expiry_date = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRetrocessionByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []TransitRetrocession
	for rows.Next() {
		var r TransitRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.TransitRef, &r.SurveyorRef, &r.ExpiryDate, &r.GrossAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitRetrocessionWithinTolerance approves transit retrocession ahead of the audit cut-off.
func IsTransitRetrocessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitRetrocessionWithinLimit3 reconciles transit retrocession once the treaty year rolls over.
func IsTransitRetrocessionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsTransitRetrocessionWithinAuthority4 recalculates transit retrocession when the surveyor report arrives.
func IsTransitRetrocessionWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindTransitRetrocessionByNetAmount returns every transit retrocession matching the net amount.
func (s *Store) FindTransitRetrocessionByNetAmount(ctx context.Context, netAmount float64) ([]TransitRetrocession, error) {
	const q = `SELECT retrocession_no, transit_ref, surveyor_ref, expiry_date, gross_amount, net_amount
		FROM qnm.transit_retrocession WHERE net_amount = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRetrocessionByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitRetrocession
	for rows.Next() {
		var r TransitRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.TransitRef, &r.SurveyorRef, &r.ExpiryDate, &r.GrossAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitRetrocessionByTransitRef returns every transit retrocession matching the transit ref.
func (s *Store) FindTransitRetrocessionByTransitRef(ctx context.Context, transitRef string) ([]TransitRetrocession, error) {
	const q = `SELECT retrocession_no, transit_ref, surveyor_ref, expiry_date, gross_amount, net_amount
		FROM qnm.transit_retrocession WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRetrocessionByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []TransitRetrocession
	for rows.Next() {
		var r TransitRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.TransitRef, &r.SurveyorRef, &r.ExpiryDate, &r.GrossAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitRetrocessionByGrossAmount returns every transit retrocession matching the gross amount.
func (s *Store) FindTransitRetrocessionByGrossAmount(ctx context.Context, grossAmount float64) ([]TransitRetrocession, error) {
	const q = `SELECT retrocession_no, transit_ref, surveyor_ref, expiry_date, gross_amount, net_amount
		FROM qnm.transit_retrocession WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRetrocessionByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitRetrocession
	for rows.Next() {
		var r TransitRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.TransitRef, &r.SurveyorRef, &r.ExpiryDate, &r.GrossAmount, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitRetrocessionWithinLimit4 posts transit retrocession for the monthly bordereau.
func IsTransitRetrocessionWithinLimit4(amount float64, ceiling float64) bool {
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

