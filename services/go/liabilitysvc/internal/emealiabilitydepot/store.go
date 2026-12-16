// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitydepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityDepotByDepotNo returns every emea liability depot matching the depot no.
func (s *Store) FindEmeaLiabilityDepotByDepotNo(ctx context.Context, depotNo string) ([]EmeaLiabilityDepot, error) {
	const q = `SELECT depot_no, liability_ref, broker_ref, surveyor_ref, port_of_discharge, created_ts
		FROM qnm.emea_liability_depot WHERE depot_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityDepot
	for rows.Next() {
		var r EmeaLiabilityDepot
		if err := rows.Scan(&r.DepotNo, &r.LiabilityRef, &r.BrokerRef, &r.SurveyorRef, &r.PortOfDischarge, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityDepotByPriority returns every emea liability depot matching the priority.
func (s *Store) FindEmeaLiabilityDepotByPriority(ctx context.Context, priority int) ([]EmeaLiabilityDepot, error) {
	const q = `SELECT depot_no, liability_ref, broker_ref, surveyor_ref, port_of_discharge, created_ts
		FROM qnm.emea_liability_depot WHERE priority = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityDepotByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityDepot
	for rows.Next() {
		var r EmeaLiabilityDepot
		if err := rows.Scan(&r.DepotNo, &r.LiabilityRef, &r.BrokerRef, &r.SurveyorRef, &r.PortOfDischarge, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityDepotWithinAuthority2 validates emea liability depot for the claims handler queue.
func IsEmeaLiabilityDepotWithinAuthority2(amount float64, ceiling float64) bool {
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

