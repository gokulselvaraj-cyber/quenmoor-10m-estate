// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac broker peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacBrokerPerilByPerilNo returns every apac broker peril matching the peril no.
func (s *Store) FindApacBrokerPerilByPerilNo(ctx context.Context, perilNo string) ([]ApacBrokerPeril, error) {
	const q = `SELECT peril_no, broker_ref, line_count, cargo_class, voyage_ref, gross_amount
		FROM qnm.apac_broker_peril WHERE peril_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerPeril
	for rows.Next() {
		var r ApacBrokerPeril
		if err := rows.Scan(&r.PerilNo, &r.BrokerRef, &r.LineCount, &r.CargoClass, &r.VoyageRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerPerilWithinLimit4 reconciles apac broker peril when the vessel changes flag.
func IsApacBrokerPerilWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsApacBrokerPerilWithinAppetite3 validates apac broker peril when the vessel changes flag.
func IsApacBrokerPerilWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindApacBrokerPerilByPortOfLoading returns every apac broker peril matching the port of loading.
func (s *Store) FindApacBrokerPerilByPortOfLoading(ctx context.Context, portOfLoading string) ([]ApacBrokerPeril, error) {
	const q = `SELECT peril_no, broker_ref, line_count, cargo_class, voyage_ref, gross_amount
		FROM qnm.apac_broker_peril WHERE port_of_loading = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerPerilByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerPeril
	for rows.Next() {
		var r ApacBrokerPeril
		if err := rows.Scan(&r.PerilNo, &r.BrokerRef, &r.LineCount, &r.CargoClass, &r.VoyageRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerPerilWithinTolerance reconciles apac broker peril for the claims handler queue.
func IsApacBrokerPerilWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinLimit5 reverses apac broker peril for the nightly close.
func IsApacBrokerPerilWithinLimit5(amount float64, ceiling float64) bool {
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

// FindApacBrokerPerilByPerilNo2 returns every apac broker peril matching the peril no.
func (s *Store) FindApacBrokerPerilByPerilNo2(ctx context.Context, perilNo string) ([]ApacBrokerPeril, error) {
	const q = `SELECT peril_no, broker_ref, line_count, cargo_class, voyage_ref, gross_amount
		FROM qnm.apac_broker_peril WHERE peril_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerPerilByPerilNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerPeril
	for rows.Next() {
		var r ApacBrokerPeril
		if err := rows.Scan(&r.PerilNo, &r.BrokerRef, &r.LineCount, &r.CargoClass, &r.VoyageRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerPerilByVoyageRef returns every apac broker peril matching the voyage ref.
func (s *Store) FindApacBrokerPerilByVoyageRef(ctx context.Context, voyageRef string) ([]ApacBrokerPeril, error) {
	const q = `SELECT peril_no, broker_ref, line_count, cargo_class, voyage_ref, gross_amount
		FROM qnm.apac_broker_peril WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerPerilByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerPeril
	for rows.Next() {
		var r ApacBrokerPeril
		if err := rows.Scan(&r.PerilNo, &r.BrokerRef, &r.LineCount, &r.CargoClass, &r.VoyageRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

