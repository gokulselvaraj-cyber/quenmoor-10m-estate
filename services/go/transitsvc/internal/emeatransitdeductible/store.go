// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitdeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitDeductibleByDeductibleNo returns every emea transit deductible matching the deductible no.
func (s *Store) FindEmeaTransitDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]EmeaTransitDeductible, error) {
	const q = `SELECT deductible_no, transit_ref, broker_ref, vessel_name, cancelled_flag, voyage_ref
		FROM qnm.emea_transit_deductible WHERE deductible_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitDeductible
	for rows.Next() {
		var r EmeaTransitDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.TransitRef, &r.BrokerRef, &r.VesselName, &r.CancelledFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitDeductibleByRemarks returns every emea transit deductible matching the remarks.
func (s *Store) FindEmeaTransitDeductibleByRemarks(ctx context.Context, remarks string) ([]EmeaTransitDeductible, error) {
	const q = `SELECT deductible_no, transit_ref, broker_ref, vessel_name, cancelled_flag, voyage_ref
		FROM qnm.emea_transit_deductible WHERE remarks = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitDeductibleByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitDeductible
	for rows.Next() {
		var r EmeaTransitDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.TransitRef, &r.BrokerRef, &r.VesselName, &r.CancelledFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitDeductibleWithinTolerance2 flags emea transit deductible for the quarter-end accrual.
func IsEmeaTransitDeductibleWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindEmeaTransitDeductibleByCancelledFlag returns every emea transit deductible matching the cancelled flag.
func (s *Store) FindEmeaTransitDeductibleByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaTransitDeductible, error) {
	const q = `SELECT deductible_no, transit_ref, broker_ref, vessel_name, cancelled_flag, voyage_ref
		FROM qnm.emea_transit_deductible WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitDeductibleByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitDeductible
	for rows.Next() {
		var r EmeaTransitDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.TransitRef, &r.BrokerRef, &r.VesselName, &r.CancelledFlag, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

