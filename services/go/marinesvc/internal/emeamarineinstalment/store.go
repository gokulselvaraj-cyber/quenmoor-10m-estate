// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineInstalmentByInstalmentNo returns every emea marine instalment matching the instalment no.
func (s *Store) FindEmeaMarineInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]EmeaMarineInstalment, error) {
	const q = `SELECT instalment_no, marine_ref, voyage_ref, approved_flag, line_count, settlement_date
		FROM qnm.emea_marine_instalment WHERE instalment_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineInstalment
	for rows.Next() {
		var r EmeaMarineInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.MarineRef, &r.VoyageRef, &r.ApprovedFlag, &r.LineCount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineInstalmentByVoyageRef returns every emea marine instalment matching the voyage ref.
func (s *Store) FindEmeaMarineInstalmentByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaMarineInstalment, error) {
	const q = `SELECT instalment_no, marine_ref, voyage_ref, approved_flag, line_count, settlement_date
		FROM qnm.emea_marine_instalment WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineInstalmentByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineInstalment
	for rows.Next() {
		var r EmeaMarineInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.MarineRef, &r.VoyageRef, &r.ApprovedFlag, &r.LineCount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineInstalmentWithinLimit3 approves emea marine instalment before it reaches the ledger.
func IsEmeaMarineInstalmentWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaMarineInstalmentWithinAppetite4 validates emea marine instalment so finance can reconcile.
func IsEmeaMarineInstalmentWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaMarineInstalmentByPortOfLoading returns every emea marine instalment matching the port of loading.
func (s *Store) FindEmeaMarineInstalmentByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaMarineInstalment, error) {
	const q = `SELECT instalment_no, marine_ref, voyage_ref, approved_flag, line_count, settlement_date
		FROM qnm.emea_marine_instalment WHERE port_of_loading = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineInstalmentByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineInstalment
	for rows.Next() {
		var r EmeaMarineInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.MarineRef, &r.VoyageRef, &r.ApprovedFlag, &r.LineCount, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

