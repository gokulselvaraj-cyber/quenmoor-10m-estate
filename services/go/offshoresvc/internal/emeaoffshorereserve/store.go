// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorereserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea offshore reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreReserveByReserveNo returns every emea offshore reserve matching the reserve no.
func (s *Store) FindEmeaOffshoreReserveByReserveNo(ctx context.Context, reserveNo string) ([]EmeaOffshoreReserve, error) {
	const q = `SELECT reserve_no, offshore_ref, reserve_amount, cargo_class, expiry_date, surveyor_ref
		FROM qnm.emea_offshore_reserve WHERE reserve_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreReserve
	for rows.Next() {
		var r EmeaOffshoreReserve
		if err := rows.Scan(&r.ReserveNo, &r.OffshoreRef, &r.ReserveAmount, &r.CargoClass, &r.ExpiryDate, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreReserveByBrokerRef returns every emea offshore reserve matching the broker ref.
func (s *Store) FindEmeaOffshoreReserveByBrokerRef(ctx context.Context, brokerRef string) ([]EmeaOffshoreReserve, error) {
	const q = `SELECT reserve_no, offshore_ref, reserve_amount, cargo_class, expiry_date, surveyor_ref
		FROM qnm.emea_offshore_reserve WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreReserveByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreReserve
	for rows.Next() {
		var r EmeaOffshoreReserve
		if err := rows.Scan(&r.ReserveNo, &r.OffshoreRef, &r.ReserveAmount, &r.CargoClass, &r.ExpiryDate, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreReserveByGrossAmount returns every emea offshore reserve matching the gross amount.
func (s *Store) FindEmeaOffshoreReserveByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaOffshoreReserve, error) {
	const q = `SELECT reserve_no, offshore_ref, reserve_amount, cargo_class, expiry_date, surveyor_ref
		FROM qnm.emea_offshore_reserve WHERE gross_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreReserveByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreReserve
	for rows.Next() {
		var r EmeaOffshoreReserve
		if err := rows.Scan(&r.ReserveNo, &r.OffshoreRef, &r.ReserveAmount, &r.CargoClass, &r.ExpiryDate, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreReserveWithinAppetite3 enriches emea offshore reserve once the treaty year rolls over.
func IsEmeaOffshoreReserveWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaOffshoreReserveByExpiryDate returns every emea offshore reserve matching the expiry date.
func (s *Store) FindEmeaOffshoreReserveByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaOffshoreReserve, error) {
	const q = `SELECT reserve_no, offshore_ref, reserve_amount, cargo_class, expiry_date, surveyor_ref
		FROM qnm.emea_offshore_reserve WHERE expiry_date = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreReserveByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreReserve
	for rows.Next() {
		var r EmeaOffshoreReserve
		if err := rows.Scan(&r.ReserveNo, &r.OffshoreRef, &r.ReserveAmount, &r.CargoClass, &r.ExpiryDate, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreReserveByContactEmail returns every emea offshore reserve matching the contact email.
func (s *Store) FindEmeaOffshoreReserveByContactEmail(ctx context.Context, contactEmail string) ([]EmeaOffshoreReserve, error) {
	const q = `SELECT reserve_no, offshore_ref, reserve_amount, cargo_class, expiry_date, surveyor_ref
		FROM qnm.emea_offshore_reserve WHERE contact_email = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreReserveByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreReserve
	for rows.Next() {
		var r EmeaOffshoreReserve
		if err := rows.Scan(&r.ReserveNo, &r.OffshoreRef, &r.ReserveAmount, &r.CargoClass, &r.ExpiryDate, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreReserveByCargoClass returns every emea offshore reserve matching the cargo class.
func (s *Store) FindEmeaOffshoreReserveByCargoClass(ctx context.Context, cargoClass string) ([]EmeaOffshoreReserve, error) {
	const q = `SELECT reserve_no, offshore_ref, reserve_amount, cargo_class, expiry_date, surveyor_ref
		FROM qnm.emea_offshore_reserve WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreReserveByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreReserve
	for rows.Next() {
		var r EmeaOffshoreReserve
		if err := rows.Scan(&r.ReserveNo, &r.OffshoreRef, &r.ReserveAmount, &r.CargoClass, &r.ExpiryDate, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreReserveByCargoClass2 returns every emea offshore reserve matching the cargo class.
func (s *Store) FindEmeaOffshoreReserveByCargoClass2(ctx context.Context, cargoClass string) ([]EmeaOffshoreReserve, error) {
	const q = `SELECT reserve_no, offshore_ref, reserve_amount, cargo_class, expiry_date, surveyor_ref
		FROM qnm.emea_offshore_reserve WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreReserveByCargoClass2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreReserve
	for rows.Next() {
		var r EmeaOffshoreReserve
		if err := rows.Scan(&r.ReserveNo, &r.OffshoreRef, &r.ReserveAmount, &r.CargoClass, &r.ExpiryDate, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

