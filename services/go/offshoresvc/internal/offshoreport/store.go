// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreport

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads offshore port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshorePortByPortNo returns every offshore port matching the port no.
func (s *Store) FindOffshorePortByPortNo(ctx context.Context, portNo string) ([]OffshorePort, error) {
	const q = `SELECT port_no, offshore_ref, broker_ref, surveyor_ref, gross_amount, created_ts
		FROM qnm.offshore_port WHERE port_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshorePortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []OffshorePort
	for rows.Next() {
		var r OffshorePort
		if err := rows.Scan(&r.PortNo, &r.OffshoreRef, &r.BrokerRef, &r.SurveyorRef, &r.GrossAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshorePortByBrokerRef returns every offshore port matching the broker ref.
func (s *Store) FindOffshorePortByBrokerRef(ctx context.Context, brokerRef string) ([]OffshorePort, error) {
	const q = `SELECT port_no, offshore_ref, broker_ref, surveyor_ref, gross_amount, created_ts
		FROM qnm.offshore_port WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshorePortByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []OffshorePort
	for rows.Next() {
		var r OffshorePort
		if err := rows.Scan(&r.PortNo, &r.OffshoreRef, &r.BrokerRef, &r.SurveyorRef, &r.GrossAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshorePortByOffshoreRef returns every offshore port matching the offshore ref.
func (s *Store) FindOffshorePortByOffshoreRef(ctx context.Context, offshoreRef string) ([]OffshorePort, error) {
	const q = `SELECT port_no, offshore_ref, broker_ref, surveyor_ref, gross_amount, created_ts
		FROM qnm.offshore_port WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshorePortByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []OffshorePort
	for rows.Next() {
		var r OffshorePort
		if err := rows.Scan(&r.PortNo, &r.OffshoreRef, &r.BrokerRef, &r.SurveyorRef, &r.GrossAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshorePortByPortNo2 returns every offshore port matching the port no.
func (s *Store) FindOffshorePortByPortNo2(ctx context.Context, portNo string) ([]OffshorePort, error) {
	const q = `SELECT port_no, offshore_ref, broker_ref, surveyor_ref, gross_amount, created_ts
		FROM qnm.offshore_port WHERE port_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshorePortByPortNo2: %w", err)
	}
	defer rows.Close()
	var out []OffshorePort
	for rows.Next() {
		var r OffshorePort
		if err := rows.Scan(&r.PortNo, &r.OffshoreRef, &r.BrokerRef, &r.SurveyorRef, &r.GrossAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshorePortByBrokerRef2 returns every offshore port matching the broker ref.
func (s *Store) FindOffshorePortByBrokerRef2(ctx context.Context, brokerRef string) ([]OffshorePort, error) {
	const q = `SELECT port_no, offshore_ref, broker_ref, surveyor_ref, gross_amount, created_ts
		FROM qnm.offshore_port WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshorePortByBrokerRef2: %w", err)
	}
	defer rows.Close()
	var out []OffshorePort
	for rows.Next() {
		var r OffshorePort
		if err := rows.Scan(&r.PortNo, &r.OffshoreRef, &r.BrokerRef, &r.SurveyorRef, &r.GrossAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

