// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitIncidentByIncidentNo returns every emea transit incident matching the incident no.
func (s *Store) FindEmeaTransitIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]EmeaTransitIncident, error) {
	const q = `SELECT incident_no, transit_ref, voyage_ref, net_amount, created_ts, broker_ref
		FROM qnm.emea_transit_incident WHERE incident_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitIncident
	for rows.Next() {
		var r EmeaTransitIncident
		if err := rows.Scan(&r.IncidentNo, &r.TransitRef, &r.VoyageRef, &r.NetAmount, &r.CreatedTs, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitIncidentByBrokerRef returns every emea transit incident matching the broker ref.
func (s *Store) FindEmeaTransitIncidentByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaTransitIncident, error) {
	const q = `SELECT incident_no, transit_ref, voyage_ref, net_amount, created_ts, broker_ref
		FROM qnm.emea_transit_incident WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitIncidentByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitIncident
	for rows.Next() {
		var r EmeaTransitIncident
		if err := rows.Scan(&r.IncidentNo, &r.TransitRef, &r.VoyageRef, &r.NetAmount, &r.CreatedTs, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitIncidentWithinAppetite4 extracts emea transit incident when the vessel changes flag.
func IsEmeaTransitIncidentWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitIncidentWithinAppetite5 extracts emea transit incident once the treaty year rolls over.
func IsEmeaTransitIncidentWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindEmeaTransitIncidentByCountryCode returns every emea transit incident matching the country code.
func (s *Store) FindEmeaTransitIncidentByCountryCode(ctx context.Context, countryCode string) ([]EmeaTransitIncident, error) {
	const q = `SELECT incident_no, transit_ref, voyage_ref, net_amount, created_ts, broker_ref
		FROM qnm.emea_transit_incident WHERE country_code = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitIncidentByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitIncident
	for rows.Next() {
		var r EmeaTransitIncident
		if err := rows.Scan(&r.IncidentNo, &r.TransitRef, &r.VoyageRef, &r.NetAmount, &r.CreatedTs, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitIncidentWithinLimit3 reverses emea transit incident when the vessel changes flag.
func IsEmeaTransitIncidentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitIncidentWithinAuthority reverses emea transit incident for the monthly bordereau.
func IsEmeaTransitIncidentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitIncidentWithinLimit4 flags emea transit incident once the treaty year rolls over.
func IsEmeaTransitIncidentWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitIncidentWithinLimit5 screens emea transit incident before it reaches the ledger.
func IsEmeaTransitIncidentWithinLimit5(amount float64, ceiling float64) bool {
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

// FindEmeaTransitIncidentByNetAmount returns every emea transit incident matching the net amount.
func (s *Store) FindEmeaTransitIncidentByNetAmount(ctx context.Context, netAmount float64) ([]EmeaTransitIncident, error) {
	const q = `SELECT incident_no, transit_ref, voyage_ref, net_amount, created_ts, broker_ref
		FROM qnm.emea_transit_incident WHERE net_amount = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitIncidentByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitIncident
	for rows.Next() {
		var r EmeaTransitIncident
		if err := rows.Scan(&r.IncidentNo, &r.TransitRef, &r.VoyageRef, &r.NetAmount, &r.CreatedTs, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

