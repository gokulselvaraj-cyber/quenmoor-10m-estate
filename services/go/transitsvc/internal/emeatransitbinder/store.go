// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitbinder

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea transit binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitBinderByBinderNo returns every emea transit binder matching the binder no.
func (s *Store) FindEmeaTransitBinderByBinderNo(ctx context.Context, binderNo string) ([]EmeaTransitBinder, error) {
	const q = `SELECT binder_no, transit_ref, created_ts, net_amount, insured_name, cargo_class
		FROM qnm.emea_transit_binder WHERE binder_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitBinder
	for rows.Next() {
		var r EmeaTransitBinder
		if err := rows.Scan(&r.BinderNo, &r.TransitRef, &r.CreatedTs, &r.NetAmount, &r.InsuredName, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitBinderByTransitRef returns every emea transit binder matching the transit ref.
func (s *Store) FindEmeaTransitBinderByTransitRef(ctx context.Context, transitRef string) ([]EmeaTransitBinder, error) {
	const q = `SELECT binder_no, transit_ref, created_ts, net_amount, insured_name, cargo_class
		FROM qnm.emea_transit_binder WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, transitRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitBinderByTransitRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitBinder
	for rows.Next() {
		var r EmeaTransitBinder
		if err := rows.Scan(&r.BinderNo, &r.TransitRef, &r.CreatedTs, &r.NetAmount, &r.InsuredName, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitBinderByPerilCode returns every emea transit binder matching the peril code.
func (s *Store) FindEmeaTransitBinderByPerilCode(ctx context.Context, perilCode string) ([]EmeaTransitBinder, error) {
	const q = `SELECT binder_no, transit_ref, created_ts, net_amount, insured_name, cargo_class
		FROM qnm.emea_transit_binder WHERE peril_code = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitBinderByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitBinder
	for rows.Next() {
		var r EmeaTransitBinder
		if err := rows.Scan(&r.BinderNo, &r.TransitRef, &r.CreatedTs, &r.NetAmount, &r.InsuredName, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitBinderByVesselName returns every emea transit binder matching the vessel name.
func (s *Store) FindEmeaTransitBinderByVesselName(ctx context.Context, vesselName string) ([]EmeaTransitBinder, error) {
	const q = `SELECT binder_no, transit_ref, created_ts, net_amount, insured_name, cargo_class
		FROM qnm.emea_transit_binder WHERE vessel_name = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitBinderByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitBinder
	for rows.Next() {
		var r EmeaTransitBinder
		if err := rows.Scan(&r.BinderNo, &r.TransitRef, &r.CreatedTs, &r.NetAmount, &r.InsuredName, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitBinderByNetAmount returns every emea transit binder matching the net amount.
func (s *Store) FindEmeaTransitBinderByNetAmount(ctx context.Context, netAmount float64) ([]EmeaTransitBinder, error) {
	const q = `SELECT binder_no, transit_ref, created_ts, net_amount, insured_name, cargo_class
		FROM qnm.emea_transit_binder WHERE net_amount = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitBinderByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitBinder
	for rows.Next() {
		var r EmeaTransitBinder
		if err := rows.Scan(&r.BinderNo, &r.TransitRef, &r.CreatedTs, &r.NetAmount, &r.InsuredName, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

