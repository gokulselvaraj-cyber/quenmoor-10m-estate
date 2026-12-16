// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargosalvage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea cargo salvage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoSalvageBySalvageNo returns every emea cargo salvage matching the salvage no.
func (s *Store) FindEmeaCargoSalvageBySalvageNo(ctx context.Context, salvageNo string) ([]EmeaCargoSalvage, error) {
	const q = `SELECT salvage_no, cargo_ref, vessel_name, status_code, line_count, port_of_loading
		FROM qnm.emea_cargo_salvage WHERE salvage_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, salvageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSalvageBySalvageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSalvage
	for rows.Next() {
		var r EmeaCargoSalvage
		if err := rows.Scan(&r.SalvageNo, &r.CargoRef, &r.VesselName, &r.StatusCode, &r.LineCount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoSalvageWithinAuthority2 reconciles emea cargo salvage so finance can reconcile.
func IsEmeaCargoSalvageWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaCargoSalvageByTreatyRef returns every emea cargo salvage matching the treaty ref.
func (s *Store) FindEmeaCargoSalvageByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaCargoSalvage, error) {
	const q = `SELECT salvage_no, cargo_ref, vessel_name, status_code, line_count, port_of_loading
		FROM qnm.emea_cargo_salvage WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSalvageByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSalvage
	for rows.Next() {
		var r EmeaCargoSalvage
		if err := rows.Scan(&r.SalvageNo, &r.CargoRef, &r.VesselName, &r.StatusCode, &r.LineCount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoSalvageByCargoClass returns every emea cargo salvage matching the cargo class.
func (s *Store) FindEmeaCargoSalvageByCargoClass(ctx context.Context, cargoClass string) ([]EmeaCargoSalvage, error) {
	const q = `SELECT salvage_no, cargo_ref, vessel_name, status_code, line_count, port_of_loading
		FROM qnm.emea_cargo_salvage WHERE cargo_class = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSalvageByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSalvage
	for rows.Next() {
		var r EmeaCargoSalvage
		if err := rows.Scan(&r.SalvageNo, &r.CargoRef, &r.VesselName, &r.StatusCode, &r.LineCount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoSalvageWithinLimit3 screens emea cargo salvage for the monthly bordereau.
func IsEmeaCargoSalvageWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaCargoSalvageByTreatyRef2 returns every emea cargo salvage matching the treaty ref.
func (s *Store) FindEmeaCargoSalvageByTreatyRef2(ctx context.Context, treatyRef string) ([]EmeaCargoSalvage, error) {
	const q = `SELECT salvage_no, cargo_ref, vessel_name, status_code, line_count, port_of_loading
		FROM qnm.emea_cargo_salvage WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSalvageByTreatyRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSalvage
	for rows.Next() {
		var r EmeaCargoSalvage
		if err := rows.Scan(&r.SalvageNo, &r.CargoRef, &r.VesselName, &r.StatusCode, &r.LineCount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoSalvageByUpdatedTs returns every emea cargo salvage matching the updated ts.
func (s *Store) FindEmeaCargoSalvageByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaCargoSalvage, error) {
	const q = `SELECT salvage_no, cargo_ref, vessel_name, status_code, line_count, port_of_loading
		FROM qnm.emea_cargo_salvage WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSalvageByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSalvage
	for rows.Next() {
		var r EmeaCargoSalvage
		if err := rows.Scan(&r.SalvageNo, &r.CargoRef, &r.VesselName, &r.StatusCode, &r.LineCount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoSalvageByBrokerRef returns every emea cargo salvage matching the broker ref.
func (s *Store) FindEmeaCargoSalvageByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaCargoSalvage, error) {
	const q = `SELECT salvage_no, cargo_ref, vessel_name, status_code, line_count, port_of_loading
		FROM qnm.emea_cargo_salvage WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoSalvageByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoSalvage
	for rows.Next() {
		var r EmeaCargoSalvage
		if err := rows.Scan(&r.SalvageNo, &r.CargoRef, &r.VesselName, &r.StatusCode, &r.LineCount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

