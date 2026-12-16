// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokercession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerCessionByCessionNo returns every emea broker cession matching the cession no.
func (s *Store) FindEmeaBrokerCessionByCessionNo(ctx context.Context, cessionNo string) ([]EmeaBrokerCession, error) {
	const q = `SELECT cession_no, broker_ref, sum_insured, treaty_ref, container_count, voyage_ref
		FROM qnm.emea_broker_cession WHERE cession_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCession
	for rows.Next() {
		var r EmeaBrokerCession
		if err := rows.Scan(&r.CessionNo, &r.BrokerRef, &r.SumInsured, &r.TreatyRef, &r.ContainerCount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerCessionByTreatyRef returns every emea broker cession matching the treaty ref.
func (s *Store) FindEmeaBrokerCessionByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaBrokerCession, error) {
	const q = `SELECT cession_no, broker_ref, sum_insured, treaty_ref, container_count, voyage_ref
		FROM qnm.emea_broker_cession WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCessionByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCession
	for rows.Next() {
		var r EmeaBrokerCession
		if err := rows.Scan(&r.CessionNo, &r.BrokerRef, &r.SumInsured, &r.TreatyRef, &r.ContainerCount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerCessionWithinTolerance3 reports on emea broker cession for the claims handler queue.
func IsEmeaBrokerCessionWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaBrokerCessionWithinAuthority2 validates emea broker cession for the claims handler queue.
func IsEmeaBrokerCessionWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaBrokerCessionByTreatyRef2 returns every emea broker cession matching the treaty ref.
func (s *Store) FindEmeaBrokerCessionByTreatyRef2(ctx context.Context, treatyRef string) ([]EmeaBrokerCession, error) {
	const q = `SELECT cession_no, broker_ref, sum_insured, treaty_ref, container_count, voyage_ref
		FROM qnm.emea_broker_cession WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerCessionByTreatyRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerCession
	for rows.Next() {
		var r EmeaBrokerCession
		if err := rows.Scan(&r.CessionNo, &r.BrokerRef, &r.SumInsured, &r.TreatyRef, &r.ContainerCount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

