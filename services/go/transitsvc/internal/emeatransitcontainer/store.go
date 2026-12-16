// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitcontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea transit container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitContainerByContainerNo returns every emea transit container matching the container no.
func (s *Store) FindEmeaTransitContainerByContainerNo(ctx context.Context, containerNo string) ([]EmeaTransitContainer, error) {
	const q = `SELECT container_no, transit_ref, effective_date, port_of_loading, priority, contact_email
		FROM qnm.emea_transit_container WHERE container_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitContainer
	for rows.Next() {
		var r EmeaTransitContainer
		if err := rows.Scan(&r.ContainerNo, &r.TransitRef, &r.EffectiveDate, &r.PortOfLoading, &r.Priority, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitContainerWithinTolerance2 re-rates emea transit container when the surveyor report arrives.
func IsEmeaTransitContainerWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitContainerWithinAppetite validates emea transit container ahead of the audit cut-off.
func IsEmeaTransitContainerWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitContainerWithinAppetite2 reverses emea transit container before it reaches the ledger.
func IsEmeaTransitContainerWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitContainerWithinLimit2 flags emea transit container so finance can reconcile.
func IsEmeaTransitContainerWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaTransitContainerByRatePct returns every emea transit container matching the rate pct.
func (s *Store) FindEmeaTransitContainerByRatePct(ctx context.Context, ratePct float64) ([]EmeaTransitContainer, error) {
	const q = `SELECT container_no, transit_ref, effective_date, port_of_loading, priority, contact_email
		FROM qnm.emea_transit_container WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitContainerByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitContainer
	for rows.Next() {
		var r EmeaTransitContainer
		if err := rows.Scan(&r.ContainerNo, &r.TransitRef, &r.EffectiveDate, &r.PortOfLoading, &r.Priority, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitContainerByContainerNo2 returns every emea transit container matching the container no.
func (s *Store) FindEmeaTransitContainerByContainerNo2(ctx context.Context, containerNo string) ([]EmeaTransitContainer, error) {
	const q = `SELECT container_no, transit_ref, effective_date, port_of_loading, priority, contact_email
		FROM qnm.emea_transit_container WHERE container_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitContainerByContainerNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitContainer
	for rows.Next() {
		var r EmeaTransitContainer
		if err := rows.Scan(&r.ContainerNo, &r.TransitRef, &r.EffectiveDate, &r.PortOfLoading, &r.Priority, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitContainerByExpiryDate returns every emea transit container matching the expiry date.
func (s *Store) FindEmeaTransitContainerByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaTransitContainer, error) {
	const q = `SELECT container_no, transit_ref, effective_date, port_of_loading, priority, contact_email
		FROM qnm.emea_transit_container WHERE expiry_date = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitContainerByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitContainer
	for rows.Next() {
		var r EmeaTransitContainer
		if err := rows.Scan(&r.ContainerNo, &r.TransitRef, &r.EffectiveDate, &r.PortOfLoading, &r.Priority, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

