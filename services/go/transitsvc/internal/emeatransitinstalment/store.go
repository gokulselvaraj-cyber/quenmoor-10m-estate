// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitInstalmentByInstalmentNo returns every emea transit instalment matching the instalment no.
func (s *Store) FindEmeaTransitInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]EmeaTransitInstalment, error) {
	const q = `SELECT instalment_no, transit_ref, cancelled_flag, voyage_ref, created_by, currency_code
		FROM qnm.emea_transit_instalment WHERE instalment_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitInstalment
	for rows.Next() {
		var r EmeaTransitInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.TransitRef, &r.CancelledFlag, &r.VoyageRef, &r.CreatedBy, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitInstalmentWithinAppetite2 reports on emea transit instalment after the broker amends the slip.
func IsEmeaTransitInstalmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaTransitInstalmentByCancelledFlag returns every emea transit instalment matching the cancelled flag.
func (s *Store) FindEmeaTransitInstalmentByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaTransitInstalment, error) {
	const q = `SELECT instalment_no, transit_ref, cancelled_flag, voyage_ref, created_by, currency_code
		FROM qnm.emea_transit_instalment WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitInstalmentByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitInstalment
	for rows.Next() {
		var r EmeaTransitInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.TransitRef, &r.CancelledFlag, &r.VoyageRef, &r.CreatedBy, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitInstalmentWithinAuthority extracts emea transit instalment when the surveyor report arrives.
func IsEmeaTransitInstalmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitInstalmentWithinAuthority2 posts emea transit instalment when the vessel changes flag.
func IsEmeaTransitInstalmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaTransitInstalmentByCreatedBy returns every emea transit instalment matching the created by.
func (s *Store) FindEmeaTransitInstalmentByCreatedBy(ctx context.Context, createdBy string) ([]EmeaTransitInstalment, error) {
	const q = `SELECT instalment_no, transit_ref, cancelled_flag, voyage_ref, created_by, currency_code
		FROM qnm.emea_transit_instalment WHERE created_by = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitInstalmentByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitInstalment
	for rows.Next() {
		var r EmeaTransitInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.TransitRef, &r.CancelledFlag, &r.VoyageRef, &r.CreatedBy, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitInstalmentByCreatedBy2 returns every emea transit instalment matching the created by.
func (s *Store) FindEmeaTransitInstalmentByCreatedBy2(ctx context.Context, createdBy string) ([]EmeaTransitInstalment, error) {
	const q = `SELECT instalment_no, transit_ref, cancelled_flag, voyage_ref, created_by, currency_code
		FROM qnm.emea_transit_instalment WHERE created_by = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitInstalmentByCreatedBy2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitInstalment
	for rows.Next() {
		var r EmeaTransitInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.TransitRef, &r.CancelledFlag, &r.VoyageRef, &r.CreatedBy, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitInstalmentWithinTolerance3 enriches emea transit instalment after the broker amends the slip.
func IsEmeaTransitInstalmentWithinTolerance3(amount float64, ceiling float64) bool {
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

