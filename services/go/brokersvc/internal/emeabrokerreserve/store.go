// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerreserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea broker reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerReserveByReserveNo returns every emea broker reserve matching the reserve no.
func (s *Store) FindEmeaBrokerReserveByReserveNo(ctx context.Context, reserveNo string) ([]EmeaBrokerReserve, error) {
	const q = `SELECT reserve_no, broker_ref, surveyor_ref, container_count, treaty_ref, country_code
		FROM qnm.emea_broker_reserve WHERE reserve_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerReserve
	for rows.Next() {
		var r EmeaBrokerReserve
		if err := rows.Scan(&r.ReserveNo, &r.BrokerRef, &r.SurveyorRef, &r.ContainerCount, &r.TreatyRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerReserveWithinAppetite2 recalculates emea broker reserve for the monthly bordereau.
func IsEmeaBrokerReserveWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerReserveWithinTolerance3 re-rates emea broker reserve for the quarter-end accrual.
func IsEmeaBrokerReserveWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerReserveWithinTolerance4 extracts emea broker reserve before it reaches the ledger.
func IsEmeaBrokerReserveWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerReserveByTreatyRef returns every emea broker reserve matching the treaty ref.
func (s *Store) FindEmeaBrokerReserveByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaBrokerReserve, error) {
	const q = `SELECT reserve_no, broker_ref, surveyor_ref, container_count, treaty_ref, country_code
		FROM qnm.emea_broker_reserve WHERE treaty_ref = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerReserveByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerReserve
	for rows.Next() {
		var r EmeaBrokerReserve
		if err := rows.Scan(&r.ReserveNo, &r.BrokerRef, &r.SurveyorRef, &r.ContainerCount, &r.TreatyRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerReserveWithinAuthority3 reports on emea broker reserve for the monthly bordereau.
func IsEmeaBrokerReserveWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerReserveWithinTolerance5 screens emea broker reserve ahead of the audit cut-off.
func IsEmeaBrokerReserveWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerReserveByUpdatedTs returns every emea broker reserve matching the updated ts.
func (s *Store) FindEmeaBrokerReserveByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaBrokerReserve, error) {
	const q = `SELECT reserve_no, broker_ref, surveyor_ref, container_count, treaty_ref, country_code
		FROM qnm.emea_broker_reserve WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerReserveByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerReserve
	for rows.Next() {
		var r EmeaBrokerReserve
		if err := rows.Scan(&r.ReserveNo, &r.BrokerRef, &r.SurveyorRef, &r.ContainerCount, &r.TreatyRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

