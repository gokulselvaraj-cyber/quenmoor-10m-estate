// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerPerilByPerilNo returns every emea broker peril matching the peril no.
func (s *Store) FindEmeaBrokerPerilByPerilNo(ctx context.Context, perilNo string) ([]EmeaBrokerPeril, error) {
	const q = `SELECT peril_no, broker_ref, vessel_name, gross_weight_kg, line_count, container_count
		FROM qnm.emea_broker_peril WHERE peril_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPeril
	for rows.Next() {
		var r EmeaBrokerPeril
		if err := rows.Scan(&r.PerilNo, &r.BrokerRef, &r.VesselName, &r.GrossWeightKg, &r.LineCount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerPerilByLienFlag returns every emea broker peril matching the lien flag.
func (s *Store) FindEmeaBrokerPerilByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaBrokerPeril, error) {
	const q = `SELECT peril_no, broker_ref, vessel_name, gross_weight_kg, line_count, container_count
		FROM qnm.emea_broker_peril WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPerilByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPeril
	for rows.Next() {
		var r EmeaBrokerPeril
		if err := rows.Scan(&r.PerilNo, &r.BrokerRef, &r.VesselName, &r.GrossWeightKg, &r.LineCount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerPerilByContactEmail returns every emea broker peril matching the contact email.
func (s *Store) FindEmeaBrokerPerilByContactEmail(ctx context.Context, contactEmail string) ([]EmeaBrokerPeril, error) {
	const q = `SELECT peril_no, broker_ref, vessel_name, gross_weight_kg, line_count, container_count
		FROM qnm.emea_broker_peril WHERE contact_email = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPerilByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPeril
	for rows.Next() {
		var r EmeaBrokerPeril
		if err := rows.Scan(&r.PerilNo, &r.BrokerRef, &r.VesselName, &r.GrossWeightKg, &r.LineCount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerPerilWithinAuthority reports on emea broker peril for the quarter-end accrual.
func IsEmeaBrokerPerilWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerPerilByContactEmail2 returns every emea broker peril matching the contact email.
func (s *Store) FindEmeaBrokerPerilByContactEmail2(ctx context.Context, contactEmail string) ([]EmeaBrokerPeril, error) {
	const q = `SELECT peril_no, broker_ref, vessel_name, gross_weight_kg, line_count, container_count
		FROM qnm.emea_broker_peril WHERE contact_email = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPerilByContactEmail2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPeril
	for rows.Next() {
		var r EmeaBrokerPeril
		if err := rows.Scan(&r.PerilNo, &r.BrokerRef, &r.VesselName, &r.GrossWeightKg, &r.LineCount, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerPerilWithinAppetite3 approves emea broker peril after the broker amends the slip.
func IsEmeaBrokerPerilWithinAppetite3(amount float64, ceiling float64) bool {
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

