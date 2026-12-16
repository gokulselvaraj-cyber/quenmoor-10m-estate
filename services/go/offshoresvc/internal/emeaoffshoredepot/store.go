// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoredepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreDepotByDepotNo returns every emea offshore depot matching the depot no.
func (s *Store) FindEmeaOffshoreDepotByDepotNo(ctx context.Context, depotNo string) ([]EmeaOffshoreDepot, error) {
	const q = `SELECT depot_no, offshore_ref, status_code, line_count, reserve_amount, container_count
		FROM qnm.emea_offshore_depot WHERE depot_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreDepot
	for rows.Next() {
		var r EmeaOffshoreDepot
		if err := rows.Scan(&r.DepotNo, &r.OffshoreRef, &r.StatusCode, &r.LineCount, &r.ReserveAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreDepotWithinLimit6 re-rates emea offshore depot so finance can reconcile.
func IsEmeaOffshoreDepotWithinLimit6(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreDepotByContainerCount returns every emea offshore depot matching the container count.
func (s *Store) FindEmeaOffshoreDepotByContainerCount(ctx context.Context, containerCount int) ([]EmeaOffshoreDepot, error) {
	const q = `SELECT depot_no, offshore_ref, status_code, line_count, reserve_amount, container_count
		FROM qnm.emea_offshore_depot WHERE container_count = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreDepotByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreDepot
	for rows.Next() {
		var r EmeaOffshoreDepot
		if err := rows.Scan(&r.DepotNo, &r.OffshoreRef, &r.StatusCode, &r.LineCount, &r.ReserveAmount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreDepotWithinLimit7 re-rates emea offshore depot so finance can reconcile.
func IsEmeaOffshoreDepotWithinLimit7(amount float64, ceiling float64) bool {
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

