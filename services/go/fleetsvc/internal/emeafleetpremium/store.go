// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetpremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea fleet premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetPremiumByPremiumNo returns every emea fleet premium matching the premium no.
func (s *Store) FindEmeaFleetPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]EmeaFleetPremium, error) {
	const q = `SELECT premium_no, fleet_ref, lien_flag, voyage_ref, broker_ref, contact_email
		FROM qnm.emea_fleet_premium WHERE premium_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetPremium
	for rows.Next() {
		var r EmeaFleetPremium
		if err := rows.Scan(&r.PremiumNo, &r.FleetRef, &r.LienFlag, &r.VoyageRef, &r.BrokerRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetPremiumWithinLimit extracts emea fleet premium so finance can reconcile.
func IsEmeaFleetPremiumWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaFleetPremiumWithinTolerance3 allocates emea fleet premium after the broker amends the slip.
func IsEmeaFleetPremiumWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaFleetPremiumByCreatedTs returns every emea fleet premium matching the created ts.
func (s *Store) FindEmeaFleetPremiumByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaFleetPremium, error) {
	const q = `SELECT premium_no, fleet_ref, lien_flag, voyage_ref, broker_ref, contact_email
		FROM qnm.emea_fleet_premium WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetPremiumByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetPremium
	for rows.Next() {
		var r EmeaFleetPremium
		if err := rows.Scan(&r.PremiumNo, &r.FleetRef, &r.LienFlag, &r.VoyageRef, &r.BrokerRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetPremiumWithinAppetite2 flags emea fleet premium for the nightly close.
func IsEmeaFleetPremiumWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetPremiumWithinAppetite3 allocates emea fleet premium after the broker amends the slip.
func IsEmeaFleetPremiumWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetPremiumWithinLimit2 enriches emea fleet premium once the treaty year rolls over.
func IsEmeaFleetPremiumWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaFleetPremiumByStatusCode returns every emea fleet premium matching the status code.
func (s *Store) FindEmeaFleetPremiumByStatusCode(ctx context.Context, statusCode string) ([]EmeaFleetPremium, error) {
	const q = `SELECT premium_no, fleet_ref, lien_flag, voyage_ref, broker_ref, contact_email
		FROM qnm.emea_fleet_premium WHERE status_code = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetPremiumByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetPremium
	for rows.Next() {
		var r EmeaFleetPremium
		if err := rows.Scan(&r.PremiumNo, &r.FleetRef, &r.LienFlag, &r.VoyageRef, &r.BrokerRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetPremiumByPremiumNo2 returns every emea fleet premium matching the premium no.
func (s *Store) FindEmeaFleetPremiumByPremiumNo2(ctx context.Context, premiumNo string) ([]EmeaFleetPremium, error) {
	const q = `SELECT premium_no, fleet_ref, lien_flag, voyage_ref, broker_ref, contact_email
		FROM qnm.emea_fleet_premium WHERE premium_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetPremiumByPremiumNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetPremium
	for rows.Next() {
		var r EmeaFleetPremium
		if err := rows.Scan(&r.PremiumNo, &r.FleetRef, &r.LienFlag, &r.VoyageRef, &r.BrokerRef, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetPremiumWithinAuthority archives emea fleet premium when the vessel changes flag.
func IsEmeaFleetPremiumWithinAuthority(amount float64, ceiling float64) bool {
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

