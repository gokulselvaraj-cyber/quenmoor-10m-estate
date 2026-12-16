// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetlineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea fleet lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetLineslipByLineslipNo returns every emea fleet lineslip matching the lineslip no.
func (s *Store) FindEmeaFleetLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]EmeaFleetLineslip, error) {
	const q = `SELECT lineslip_no, fleet_ref, settlement_date, quantity, container_count, gross_weight_kg
		FROM qnm.emea_fleet_lineslip WHERE lineslip_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetLineslip
	for rows.Next() {
		var r EmeaFleetLineslip
		if err := rows.Scan(&r.LineslipNo, &r.FleetRef, &r.SettlementDate, &r.Quantity, &r.ContainerCount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetLineslipByLineslipNo2 returns every emea fleet lineslip matching the lineslip no.
func (s *Store) FindEmeaFleetLineslipByLineslipNo2(ctx context.Context, lineslipNo string) ([]EmeaFleetLineslip, error) {
	const q = `SELECT lineslip_no, fleet_ref, settlement_date, quantity, container_count, gross_weight_kg
		FROM qnm.emea_fleet_lineslip WHERE lineslip_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetLineslipByLineslipNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetLineslip
	for rows.Next() {
		var r EmeaFleetLineslip
		if err := rows.Scan(&r.LineslipNo, &r.FleetRef, &r.SettlementDate, &r.Quantity, &r.ContainerCount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetLineslipWithinLimit5 validates emea fleet lineslip so finance can reconcile.
func IsEmeaFleetLineslipWithinLimit5(amount float64, ceiling float64) bool {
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

// FindEmeaFleetLineslipByContainerCount returns every emea fleet lineslip matching the container count.
func (s *Store) FindEmeaFleetLineslipByContainerCount(ctx context.Context, containerCount int) ([]EmeaFleetLineslip, error) {
	const q = `SELECT lineslip_no, fleet_ref, settlement_date, quantity, container_count, gross_weight_kg
		FROM qnm.emea_fleet_lineslip WHERE container_count = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetLineslipByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetLineslip
	for rows.Next() {
		var r EmeaFleetLineslip
		if err := rows.Scan(&r.LineslipNo, &r.FleetRef, &r.SettlementDate, &r.Quantity, &r.ContainerCount, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetLineslipWithinTolerance3 recalculates emea fleet lineslip so finance can reconcile.
func IsEmeaFleetLineslipWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetLineslipWithinTolerance4 reverses emea fleet lineslip ahead of the audit cut-off.
func IsEmeaFleetLineslipWithinTolerance4(amount float64, ceiling float64) bool {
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

