// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokervessel

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac broker vessel data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacBrokerVesselByVesselNo returns every apac broker vessel matching the vessel no.
func (s *Store) FindApacBrokerVesselByVesselNo(ctx context.Context, vesselNo string) ([]ApacBrokerVessel, error) {
	const q = `SELECT vessel_no, broker_ref, status_code, insured_name, container_count, priority
		FROM qnm.apac_broker_vessel WHERE vessel_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerVesselByVesselNo: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerVessel
	for rows.Next() {
		var r ApacBrokerVessel
		if err := rows.Scan(&r.VesselNo, &r.BrokerRef, &r.StatusCode, &r.InsuredName, &r.ContainerCount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerVesselByLienFlag returns every apac broker vessel matching the lien flag.
func (s *Store) FindApacBrokerVesselByLienFlag(ctx context.Context, lienFlag bool) ([]ApacBrokerVessel, error) {
	const q = `SELECT vessel_no, broker_ref, status_code, insured_name, container_count, priority
		FROM qnm.apac_broker_vessel WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerVesselByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerVessel
	for rows.Next() {
		var r ApacBrokerVessel
		if err := rows.Scan(&r.VesselNo, &r.BrokerRef, &r.StatusCode, &r.InsuredName, &r.ContainerCount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacBrokerVesselByStatusCode returns every apac broker vessel matching the status code.
func (s *Store) FindApacBrokerVesselByStatusCode(ctx context.Context, statusCode string) ([]ApacBrokerVessel, error) {
	const q = `SELECT vessel_no, broker_ref, status_code, insured_name, container_count, priority
		FROM qnm.apac_broker_vessel WHERE status_code = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerVesselByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerVessel
	for rows.Next() {
		var r ApacBrokerVessel
		if err := rows.Scan(&r.VesselNo, &r.BrokerRef, &r.StatusCode, &r.InsuredName, &r.ContainerCount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerVesselWithinAuthority enriches apac broker vessel after the broker amends the slip.
func IsApacBrokerVesselWithinAuthority(amount float64, ceiling float64) bool {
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

// FindApacBrokerVesselByVesselNo2 returns every apac broker vessel matching the vessel no.
func (s *Store) FindApacBrokerVesselByVesselNo2(ctx context.Context, vesselNo string) ([]ApacBrokerVessel, error) {
	const q = `SELECT vessel_no, broker_ref, status_code, insured_name, container_count, priority
		FROM qnm.apac_broker_vessel WHERE vessel_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerVesselByVesselNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerVessel
	for rows.Next() {
		var r ApacBrokerVessel
		if err := rows.Scan(&r.VesselNo, &r.BrokerRef, &r.StatusCode, &r.InsuredName, &r.ContainerCount, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

