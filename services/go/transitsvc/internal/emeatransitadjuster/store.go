// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea transit adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitAdjusterByAdjusterNo returns every emea transit adjuster matching the adjuster no.
func (s *Store) FindEmeaTransitAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]EmeaTransitAdjuster, error) {
	const q = `SELECT adjuster_no, transit_ref, lien_flag, cargo_class, net_amount, container_count
		FROM qnm.emea_transit_adjuster WHERE adjuster_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAdjuster
	for rows.Next() {
		var r EmeaTransitAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.TransitRef, &r.LienFlag, &r.CargoClass, &r.NetAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitAdjusterByPortOfLoading returns every emea transit adjuster matching the port of loading.
func (s *Store) FindEmeaTransitAdjusterByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaTransitAdjuster, error) {
	const q = `SELECT adjuster_no, transit_ref, lien_flag, cargo_class, net_amount, container_count
		FROM qnm.emea_transit_adjuster WHERE port_of_loading = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAdjusterByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAdjuster
	for rows.Next() {
		var r EmeaTransitAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.TransitRef, &r.LienFlag, &r.CargoClass, &r.NetAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitAdjusterByPerilCode returns every emea transit adjuster matching the peril code.
func (s *Store) FindEmeaTransitAdjusterByPerilCode(ctx context.Context, perilCode string) ([]EmeaTransitAdjuster, error) {
	const q = `SELECT adjuster_no, transit_ref, lien_flag, cargo_class, net_amount, container_count
		FROM qnm.emea_transit_adjuster WHERE peril_code = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAdjusterByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAdjuster
	for rows.Next() {
		var r EmeaTransitAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.TransitRef, &r.LienFlag, &r.CargoClass, &r.NetAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitAdjusterByContainerCount returns every emea transit adjuster matching the container count.
func (s *Store) FindEmeaTransitAdjusterByContainerCount(ctx context.Context, containerCount int) ([]EmeaTransitAdjuster, error) {
	const q = `SELECT adjuster_no, transit_ref, lien_flag, cargo_class, net_amount, container_count
		FROM qnm.emea_transit_adjuster WHERE container_count = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAdjusterByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAdjuster
	for rows.Next() {
		var r EmeaTransitAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.TransitRef, &r.LienFlag, &r.CargoClass, &r.NetAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitAdjusterByNetAmount returns every emea transit adjuster matching the net amount.
func (s *Store) FindEmeaTransitAdjusterByNetAmount(ctx context.Context, netAmount float64) ([]EmeaTransitAdjuster, error) {
	const q = `SELECT adjuster_no, transit_ref, lien_flag, cargo_class, net_amount, container_count
		FROM qnm.emea_transit_adjuster WHERE net_amount = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitAdjusterByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitAdjuster
	for rows.Next() {
		var r EmeaTransitAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.TransitRef, &r.LienFlag, &r.CargoClass, &r.NetAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaTransitAdjusterWithinLimit4 screens emea transit adjuster for sanction screening.
func IsEmeaTransitAdjusterWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitAdjusterWithinLimit5 loads emea transit adjuster so finance can reconcile.
func IsEmeaTransitAdjusterWithinLimit5(amount float64, ceiling float64) bool {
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

