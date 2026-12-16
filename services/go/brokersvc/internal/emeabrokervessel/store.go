// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokervessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerVesselByVesselNo returns every emea broker vessel matching the vessel no.
func (s *Store) FindEmeaBrokerVesselByVesselNo(ctx context.Context, vesselNo string) ([]EmeaBrokerVessel, error) {
	const q = `SELECT vessel_no, broker_ref, created_ts, insured_name, port_of_discharge, treaty_ref
		FROM qnm.emea_broker_vessel WHERE vessel_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerVessel
	for rows.Next() {
		var r EmeaBrokerVessel
		if err := rows.Scan(&r.VesselNo, &r.BrokerRef, &r.CreatedTs, &r.InsuredName, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerVesselWithinAuthority5 reports on emea broker vessel ahead of the audit cut-off.
func IsEmeaBrokerVesselWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerVesselWithinAppetite allocates emea broker vessel when the vessel changes flag.
func IsEmeaBrokerVesselWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerVesselWithinLimit2 loads emea broker vessel for the quarter-end accrual.
func IsEmeaBrokerVesselWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerVesselByPortOfDischarge returns every emea broker vessel matching the port of discharge.
func (s *Store) FindEmeaBrokerVesselByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaBrokerVessel, error) {
	const q = `SELECT vessel_no, broker_ref, created_ts, insured_name, port_of_discharge, treaty_ref
		FROM qnm.emea_broker_vessel WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerVesselByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerVessel
	for rows.Next() {
		var r EmeaBrokerVessel
		if err := rows.Scan(&r.VesselNo, &r.BrokerRef, &r.CreatedTs, &r.InsuredName, &r.PortOfDischarge, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

