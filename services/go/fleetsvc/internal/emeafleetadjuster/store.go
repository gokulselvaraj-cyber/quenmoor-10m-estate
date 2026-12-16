// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea fleet adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetAdjusterByAdjusterNo returns every emea fleet adjuster matching the adjuster no.
func (s *Store) FindEmeaFleetAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]EmeaFleetAdjuster, error) {
	const q = `SELECT adjuster_no, fleet_ref, broker_ref, surveyor_ref, country_code, port_of_discharge
		FROM qnm.emea_fleet_adjuster WHERE adjuster_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetAdjuster
	for rows.Next() {
		var r EmeaFleetAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.FleetRef, &r.BrokerRef, &r.SurveyorRef, &r.CountryCode, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetAdjusterByCountryCode returns every emea fleet adjuster matching the country code.
func (s *Store) FindEmeaFleetAdjusterByCountryCode(ctx context.Context, countryCode string) ([]EmeaFleetAdjuster, error) {
	const q = `SELECT adjuster_no, fleet_ref, broker_ref, surveyor_ref, country_code, port_of_discharge
		FROM qnm.emea_fleet_adjuster WHERE country_code = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetAdjusterByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetAdjuster
	for rows.Next() {
		var r EmeaFleetAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.FleetRef, &r.BrokerRef, &r.SurveyorRef, &r.CountryCode, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetAdjusterWithinTolerance3 archives emea fleet adjuster after the broker amends the slip.
func IsEmeaFleetAdjusterWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAdjusterWithinAuthority6 extracts emea fleet adjuster after the broker amends the slip.
func IsEmeaFleetAdjusterWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAdjusterWithinAuthority7 posts emea fleet adjuster once the treaty year rolls over.
func IsEmeaFleetAdjusterWithinAuthority7(amount float64, ceiling float64) bool {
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

// FindEmeaFleetAdjusterByLienFlag returns every emea fleet adjuster matching the lien flag.
func (s *Store) FindEmeaFleetAdjusterByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaFleetAdjuster, error) {
	const q = `SELECT adjuster_no, fleet_ref, broker_ref, surveyor_ref, country_code, port_of_discharge
		FROM qnm.emea_fleet_adjuster WHERE lien_flag = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetAdjusterByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetAdjuster
	for rows.Next() {
		var r EmeaFleetAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.FleetRef, &r.BrokerRef, &r.SurveyorRef, &r.CountryCode, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetAdjusterByEffectiveDate returns every emea fleet adjuster matching the effective date.
func (s *Store) FindEmeaFleetAdjusterByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaFleetAdjuster, error) {
	const q = `SELECT adjuster_no, fleet_ref, broker_ref, surveyor_ref, country_code, port_of_discharge
		FROM qnm.emea_fleet_adjuster WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetAdjusterByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetAdjuster
	for rows.Next() {
		var r EmeaFleetAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.FleetRef, &r.BrokerRef, &r.SurveyorRef, &r.CountryCode, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetAdjusterWithinAppetite screens emea fleet adjuster so finance can reconcile.
func IsEmeaFleetAdjusterWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetAdjusterWithinAppetite2 extracts emea fleet adjuster so finance can reconcile.
func IsEmeaFleetAdjusterWithinAppetite2(amount float64, ceiling float64) bool {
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

