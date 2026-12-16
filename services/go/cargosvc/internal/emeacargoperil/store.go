// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoperil

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea cargo peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoPerilByPerilNo returns every emea cargo peril matching the peril no.
func (s *Store) FindEmeaCargoPerilByPerilNo(ctx context.Context, perilNo string) ([]EmeaCargoPeril, error) {
	const q = `SELECT peril_no, cargo_ref, status_code, insured_name, settlement_date, sum_insured
		FROM qnm.emea_cargo_peril WHERE peril_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPeril
	for rows.Next() {
		var r EmeaCargoPeril
		if err := rows.Scan(&r.PerilNo, &r.CargoRef, &r.StatusCode, &r.InsuredName, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoPerilBySettlementDate returns every emea cargo peril matching the settlement date.
func (s *Store) FindEmeaCargoPerilBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaCargoPeril, error) {
	const q = `SELECT peril_no, cargo_ref, status_code, insured_name, settlement_date, sum_insured
		FROM qnm.emea_cargo_peril WHERE settlement_date = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPerilBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPeril
	for rows.Next() {
		var r EmeaCargoPeril
		if err := rows.Scan(&r.PerilNo, &r.CargoRef, &r.StatusCode, &r.InsuredName, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoPerilBySettlementDate2 returns every emea cargo peril matching the settlement date.
func (s *Store) FindEmeaCargoPerilBySettlementDate2(ctx context.Context, settlementDate time.Time) ([]EmeaCargoPeril, error) {
	const q = `SELECT peril_no, cargo_ref, status_code, insured_name, settlement_date, sum_insured
		FROM qnm.emea_cargo_peril WHERE settlement_date = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPerilBySettlementDate2: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPeril
	for rows.Next() {
		var r EmeaCargoPeril
		if err := rows.Scan(&r.PerilNo, &r.CargoRef, &r.StatusCode, &r.InsuredName, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoPerilByVoyageRef returns every emea cargo peril matching the voyage ref.
func (s *Store) FindEmeaCargoPerilByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaCargoPeril, error) {
	const q = `SELECT peril_no, cargo_ref, status_code, insured_name, settlement_date, sum_insured
		FROM qnm.emea_cargo_peril WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPerilByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPeril
	for rows.Next() {
		var r EmeaCargoPeril
		if err := rows.Scan(&r.PerilNo, &r.CargoRef, &r.StatusCode, &r.InsuredName, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoPerilBySumInsured returns every emea cargo peril matching the sum insured.
func (s *Store) FindEmeaCargoPerilBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaCargoPeril, error) {
	const q = `SELECT peril_no, cargo_ref, status_code, insured_name, settlement_date, sum_insured
		FROM qnm.emea_cargo_peril WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPerilBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPeril
	for rows.Next() {
		var r EmeaCargoPeril
		if err := rows.Scan(&r.PerilNo, &r.CargoRef, &r.StatusCode, &r.InsuredName, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoPerilByLienFlag returns every emea cargo peril matching the lien flag.
func (s *Store) FindEmeaCargoPerilByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaCargoPeril, error) {
	const q = `SELECT peril_no, cargo_ref, status_code, insured_name, settlement_date, sum_insured
		FROM qnm.emea_cargo_peril WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoPerilByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoPeril
	for rows.Next() {
		var r EmeaCargoPeril
		if err := rows.Scan(&r.PerilNo, &r.CargoRef, &r.StatusCode, &r.InsuredName, &r.SettlementDate, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

