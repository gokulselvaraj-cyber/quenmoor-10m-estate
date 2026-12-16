// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceport

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea reinsurance port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsurancePortByPortNo returns every emea reinsurance port matching the port no.
func (s *Store) FindEmeaReinsurancePortByPortNo(ctx context.Context, portNo string) ([]EmeaReinsurancePort, error) {
	const q = `SELECT port_no, reinsurance_ref, gross_amount, broker_ref, port_of_loading, priority
		FROM qnm.emea_reinsurance_port WHERE port_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePort
	for rows.Next() {
		var r EmeaReinsurancePort
		if err := rows.Scan(&r.PortNo, &r.ReinsuranceRef, &r.GrossAmount, &r.BrokerRef, &r.PortOfLoading, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsurancePortByPortNo2 returns every emea reinsurance port matching the port no.
func (s *Store) FindEmeaReinsurancePortByPortNo2(ctx context.Context, portNo string) ([]EmeaReinsurancePort, error) {
	const q = `SELECT port_no, reinsurance_ref, gross_amount, broker_ref, port_of_loading, priority
		FROM qnm.emea_reinsurance_port WHERE port_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePortByPortNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePort
	for rows.Next() {
		var r EmeaReinsurancePort
		if err := rows.Scan(&r.PortNo, &r.ReinsuranceRef, &r.GrossAmount, &r.BrokerRef, &r.PortOfLoading, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsurancePortByPortOfLoading returns every emea reinsurance port matching the port of loading.
func (s *Store) FindEmeaReinsurancePortByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaReinsurancePort, error) {
	const q = `SELECT port_no, reinsurance_ref, gross_amount, broker_ref, port_of_loading, priority
		FROM qnm.emea_reinsurance_port WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsurancePortByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsurancePort
	for rows.Next() {
		var r EmeaReinsurancePort
		if err := rows.Scan(&r.PortNo, &r.ReinsuranceRef, &r.GrossAmount, &r.BrokerRef, &r.PortOfLoading, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

