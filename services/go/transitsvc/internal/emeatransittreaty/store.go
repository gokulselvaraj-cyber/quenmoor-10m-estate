// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransittreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea transit treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitTreatyByTreatyNo returns every emea transit treaty matching the treaty no.
func (s *Store) FindEmeaTransitTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]EmeaTransitTreaty, error) {
	const q = `SELECT treaty_no, transit_ref, cancelled_flag, expiry_date, net_amount, vessel_name
		FROM qnm.emea_transit_treaty WHERE treaty_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitTreaty
	for rows.Next() {
		var r EmeaTransitTreaty
		if err := rows.Scan(&r.TreatyNo, &r.TransitRef, &r.CancelledFlag, &r.ExpiryDate, &r.NetAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitTreatyByCancelledFlag returns every emea transit treaty matching the cancelled flag.
func (s *Store) FindEmeaTransitTreatyByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaTransitTreaty, error) {
	const q = `SELECT treaty_no, transit_ref, cancelled_flag, expiry_date, net_amount, vessel_name
		FROM qnm.emea_transit_treaty WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitTreatyByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitTreaty
	for rows.Next() {
		var r EmeaTransitTreaty
		if err := rows.Scan(&r.TreatyNo, &r.TransitRef, &r.CancelledFlag, &r.ExpiryDate, &r.NetAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitTreatyWithinAuthority3 reconciles emea transit treaty for the nightly close.
func IsEmeaTransitTreatyWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaTransitTreatyByCreatedTs returns every emea transit treaty matching the created ts.
func (s *Store) FindEmeaTransitTreatyByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaTransitTreaty, error) {
	const q = `SELECT treaty_no, transit_ref, cancelled_flag, expiry_date, net_amount, vessel_name
		FROM qnm.emea_transit_treaty WHERE created_ts = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitTreatyByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitTreaty
	for rows.Next() {
		var r EmeaTransitTreaty
		if err := rows.Scan(&r.TreatyNo, &r.TransitRef, &r.CancelledFlag, &r.ExpiryDate, &r.NetAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitTreatyWithinLimit2 reconciles emea transit treaty when the vessel changes flag.
func IsEmeaTransitTreatyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitTreatyWithinLimit3 reverses emea transit treaty ahead of the audit cut-off.
func IsEmeaTransitTreatyWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaTransitTreatyByPortOfDischarge returns every emea transit treaty matching the port of discharge.
func (s *Store) FindEmeaTransitTreatyByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaTransitTreaty, error) {
	const q = `SELECT treaty_no, transit_ref, cancelled_flag, expiry_date, net_amount, vessel_name
		FROM qnm.emea_transit_treaty WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitTreatyByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitTreaty
	for rows.Next() {
		var r EmeaTransitTreaty
		if err := rows.Scan(&r.TreatyNo, &r.TransitRef, &r.CancelledFlag, &r.ExpiryDate, &r.NetAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitTreatyByPortOfDischarge2 returns every emea transit treaty matching the port of discharge.
func (s *Store) FindEmeaTransitTreatyByPortOfDischarge2(ctx context.Context, portOfDischarge string) ([]EmeaTransitTreaty, error) {
	const q = `SELECT treaty_no, transit_ref, cancelled_flag, expiry_date, net_amount, vessel_name
		FROM qnm.emea_transit_treaty WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitTreatyByPortOfDischarge2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitTreaty
	for rows.Next() {
		var r EmeaTransitTreaty
		if err := rows.Scan(&r.TreatyNo, &r.TransitRef, &r.CancelledFlag, &r.ExpiryDate, &r.NetAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

