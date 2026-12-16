// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerlineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerLineslipByLineslipNo returns every broker lineslip matching the lineslip no.
func (s *Store) FindBrokerLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]BrokerLineslip, error) {
	const q = `SELECT lineslip_no, broker_ref, voyage_ref, updated_ts, country_code, container_count
		FROM qnm.broker_lineslip WHERE lineslip_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerLineslip
	for rows.Next() {
		var r BrokerLineslip
		if err := rows.Scan(&r.LineslipNo, &r.BrokerRef, &r.VoyageRef, &r.UpdatedTs, &r.CountryCode, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerLineslipByGrossWeightKg returns every broker lineslip matching the gross weight kg.
func (s *Store) FindBrokerLineslipByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]BrokerLineslip, error) {
	const q = `SELECT lineslip_no, broker_ref, voyage_ref, updated_ts, country_code, container_count
		FROM qnm.broker_lineslip WHERE gross_weight_kg = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerLineslipByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []BrokerLineslip
	for rows.Next() {
		var r BrokerLineslip
		if err := rows.Scan(&r.LineslipNo, &r.BrokerRef, &r.VoyageRef, &r.UpdatedTs, &r.CountryCode, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerLineslipByVoyageRef returns every broker lineslip matching the voyage ref.
func (s *Store) FindBrokerLineslipByVoyageRef(ctx context.Context, voyageRef string) ([]BrokerLineslip, error) {
	const q = `SELECT lineslip_no, broker_ref, voyage_ref, updated_ts, country_code, container_count
		FROM qnm.broker_lineslip WHERE voyage_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerLineslipByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerLineslip
	for rows.Next() {
		var r BrokerLineslip
		if err := rows.Scan(&r.LineslipNo, &r.BrokerRef, &r.VoyageRef, &r.UpdatedTs, &r.CountryCode, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerLineslipWithinLimit2 approves broker lineslip before it reaches the ledger.
func IsBrokerLineslipWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerLineslipWithinAppetite extracts broker lineslip so finance can reconcile.
func IsBrokerLineslipWithinAppetite(amount float64, ceiling float64) bool {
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

// FindBrokerLineslipByCreatedBy returns every broker lineslip matching the created by.
func (s *Store) FindBrokerLineslipByCreatedBy(ctx context.Context, createdBy string) ([]BrokerLineslip, error) {
	const q = `SELECT lineslip_no, broker_ref, voyage_ref, updated_ts, country_code, container_count
		FROM qnm.broker_lineslip WHERE created_by = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerLineslipByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []BrokerLineslip
	for rows.Next() {
		var r BrokerLineslip
		if err := rows.Scan(&r.LineslipNo, &r.BrokerRef, &r.VoyageRef, &r.UpdatedTs, &r.CountryCode, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerLineslipWithinAuthority2 flags broker lineslip when the surveyor report arrives.
func IsBrokerLineslipWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsBrokerLineslipWithinTolerance2 reconciles broker lineslip after the broker amends the slip.
func IsBrokerLineslipWithinTolerance2(amount float64, ceiling float64) bool {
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

