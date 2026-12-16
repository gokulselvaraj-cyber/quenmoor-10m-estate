// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokermanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerManifestByManifestNo returns every broker manifest matching the manifest no.
func (s *Store) FindBrokerManifestByManifestNo(ctx context.Context, manifestNo string) ([]BrokerManifest, error) {
	const q = `SELECT manifest_no, broker_ref, gross_weight_kg, voyage_ref, cancelled_flag, rate_pct
		FROM qnm.broker_manifest WHERE manifest_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerManifest
	for rows.Next() {
		var r BrokerManifest
		if err := rows.Scan(&r.ManifestNo, &r.BrokerRef, &r.GrossWeightKg, &r.VoyageRef, &r.CancelledFlag, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerManifestByCancelledFlag returns every broker manifest matching the cancelled flag.
func (s *Store) FindBrokerManifestByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]BrokerManifest, error) {
	const q = `SELECT manifest_no, broker_ref, gross_weight_kg, voyage_ref, cancelled_flag, rate_pct
		FROM qnm.broker_manifest WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerManifestByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []BrokerManifest
	for rows.Next() {
		var r BrokerManifest
		if err := rows.Scan(&r.ManifestNo, &r.BrokerRef, &r.GrossWeightKg, &r.VoyageRef, &r.CancelledFlag, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerManifestWithinAuthority2 validates broker manifest when the vessel changes flag.
func IsBrokerManifestWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindBrokerManifestByPerilCode returns every broker manifest matching the peril code.
func (s *Store) FindBrokerManifestByPerilCode(ctx context.Context, perilCode string) ([]BrokerManifest, error) {
	const q = `SELECT manifest_no, broker_ref, gross_weight_kg, voyage_ref, cancelled_flag, rate_pct
		FROM qnm.broker_manifest WHERE peril_code = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerManifestByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []BrokerManifest
	for rows.Next() {
		var r BrokerManifest
		if err := rows.Scan(&r.ManifestNo, &r.BrokerRef, &r.GrossWeightKg, &r.VoyageRef, &r.CancelledFlag, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

