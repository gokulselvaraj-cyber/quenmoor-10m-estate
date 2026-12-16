// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinereserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineReserveByReserveNo returns every emea marine reserve matching the reserve no.
func (s *Store) FindEmeaMarineReserveByReserveNo(ctx context.Context, reserveNo string) ([]EmeaMarineReserve, error) {
	const q = `SELECT reserve_no, marine_ref, currency_code, container_count, voyage_ref, peril_code
		FROM qnm.emea_marine_reserve WHERE reserve_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineReserve
	for rows.Next() {
		var r EmeaMarineReserve
		if err := rows.Scan(&r.ReserveNo, &r.MarineRef, &r.CurrencyCode, &r.ContainerCount, &r.VoyageRef, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineReserveBySurveyorRef returns every emea marine reserve matching the surveyor ref.
func (s *Store) FindEmeaMarineReserveBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaMarineReserve, error) {
	const q = `SELECT reserve_no, marine_ref, currency_code, container_count, voyage_ref, peril_code
		FROM qnm.emea_marine_reserve WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineReserveBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineReserve
	for rows.Next() {
		var r EmeaMarineReserve
		if err := rows.Scan(&r.ReserveNo, &r.MarineRef, &r.CurrencyCode, &r.ContainerCount, &r.VoyageRef, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineReserveWithinAppetite4 reverses emea marine reserve ahead of the audit cut-off.
func IsEmeaMarineReserveWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaMarineReserveWithinTolerance3 reconciles emea marine reserve once the treaty year rolls over.
func IsEmeaMarineReserveWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaMarineReserveByCurrencyCode returns every emea marine reserve matching the currency code.
func (s *Store) FindEmeaMarineReserveByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaMarineReserve, error) {
	const q = `SELECT reserve_no, marine_ref, currency_code, container_count, voyage_ref, peril_code
		FROM qnm.emea_marine_reserve WHERE currency_code = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineReserveByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineReserve
	for rows.Next() {
		var r EmeaMarineReserve
		if err := rows.Scan(&r.ReserveNo, &r.MarineRef, &r.CurrencyCode, &r.ContainerCount, &r.VoyageRef, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

