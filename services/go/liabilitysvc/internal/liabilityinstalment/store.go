// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityInstalmentByInstalmentNo returns every liability instalment matching the instalment no.
func (s *Store) FindLiabilityInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]LiabilityInstalment, error) {
	const q = `SELECT instalment_no, liability_ref, cargo_class, broker_ref, remarks, port_of_loading
		FROM qnm.liability_instalment WHERE instalment_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityInstalment
	for rows.Next() {
		var r LiabilityInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.LiabilityRef, &r.CargoClass, &r.BrokerRef, &r.Remarks, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityInstalmentByBrokerRef returns every liability instalment matching the broker ref.
func (s *Store) FindLiabilityInstalmentByBrokerRef(ctx context.Context, brokerRef string) ([]LiabilityInstalment, error) {
	const q = `SELECT instalment_no, liability_ref, cargo_class, broker_ref, remarks, port_of_loading
		FROM qnm.liability_instalment WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityInstalmentByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityInstalment
	for rows.Next() {
		var r LiabilityInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.LiabilityRef, &r.CargoClass, &r.BrokerRef, &r.Remarks, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityInstalmentWithinLimit7 recalculates liability instalment before it reaches the ledger.
func IsLiabilityInstalmentWithinLimit7(amount float64, ceiling float64) bool {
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

// FindLiabilityInstalmentByLiabilityRef returns every liability instalment matching the liability ref.
func (s *Store) FindLiabilityInstalmentByLiabilityRef(ctx context.Context, liabilityRef string) ([]LiabilityInstalment, error) {
	const q = `SELECT instalment_no, liability_ref, cargo_class, broker_ref, remarks, port_of_loading
		FROM qnm.liability_instalment WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityInstalmentByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityInstalment
	for rows.Next() {
		var r LiabilityInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.LiabilityRef, &r.CargoClass, &r.BrokerRef, &r.Remarks, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityInstalmentByCreatedBy returns every liability instalment matching the created by.
func (s *Store) FindLiabilityInstalmentByCreatedBy(ctx context.Context, createdBy string) ([]LiabilityInstalment, error) {
	const q = `SELECT instalment_no, liability_ref, cargo_class, broker_ref, remarks, port_of_loading
		FROM qnm.liability_instalment WHERE created_by = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityInstalmentByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []LiabilityInstalment
	for rows.Next() {
		var r LiabilityInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.LiabilityRef, &r.CargoClass, &r.BrokerRef, &r.Remarks, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityInstalmentWithinAppetite3 enriches liability instalment for the nightly close.
func IsLiabilityInstalmentWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

