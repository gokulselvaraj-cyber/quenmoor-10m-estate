// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetcarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetCarrierByCarrierNo returns every emea fleet carrier matching the carrier no.
func (s *Store) FindEmeaFleetCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]EmeaFleetCarrier, error) {
	const q = `SELECT carrier_no, fleet_ref, port_of_loading, surveyor_ref, approved_flag, tax_amount
		FROM qnm.emea_fleet_carrier WHERE carrier_no = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCarrier
	for rows.Next() {
		var r EmeaFleetCarrier
		if err := rows.Scan(&r.CarrierNo, &r.FleetRef, &r.PortOfLoading, &r.SurveyorRef, &r.ApprovedFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetCarrierByFleetRef returns every emea fleet carrier matching the fleet ref.
func (s *Store) FindEmeaFleetCarrierByFleetRef(ctx context.Context, fleetRef string) ([]EmeaFleetCarrier, error) {
	const q = `SELECT carrier_no, fleet_ref, port_of_loading, surveyor_ref, approved_flag, tax_amount
		FROM qnm.emea_fleet_carrier WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetCarrierByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCarrier
	for rows.Next() {
		var r EmeaFleetCarrier
		if err := rows.Scan(&r.CarrierNo, &r.FleetRef, &r.PortOfLoading, &r.SurveyorRef, &r.ApprovedFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetCarrierWithinAppetite3 screens emea fleet carrier once the treaty year rolls over.
func IsEmeaFleetCarrierWithinAppetite3(amount float64, ceiling float64) bool {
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

